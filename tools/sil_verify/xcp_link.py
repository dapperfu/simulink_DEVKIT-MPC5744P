#!/usr/bin/env python3
"""An XCP on CAN master (pyxcp) for a lockstep Session, addressed by A2L names.

Reference: plans/20261223_141016_vendor-example-full-verification-reports.md

The machine only advances when the SIL harness steps it, so every pyxcp call runs on a worker
thread while the calling thread keeps stepping the Session until the call returns or a machine
time budget runs out. DAQ samples are stamped with the machine time at which they were received.
"""

from __future__ import annotations

import contextlib
import logging
import re
import struct
import sys
import threading
from pathlib import Path
from typing import Any, Callable, Iterator

import pyxcp.config  # noqa: E402
from pyxcp import Master  # noqa: E402
from pyxcp.config import create_application_from_config  # noqa: E402
from pyxcp.daq_stim import DaqList, DaqOnlinePolicy  # noqa: E402

logging.getLogger("pyxcp").setLevel(logging.ERROR)

TYPES = {"UBYTE": ("U8", ">B"), "SBYTE": ("I8", ">b"), "UWORD": ("U16", ">H"), "SWORD": ("I16", ">h"),
         "ULONG": ("U32", ">I"), "SLONG": ("I32", ">i"), "FLOAT32_IEEE": ("F32", ">f")}


# Purpose: Map A2L MEASUREMENT and CHARACTERISTIC names to address and data type.
# Rationale: Probes name signals as the A2L does (plan decision 6), so vendor and model specs
#   stay readable while their addresses differ.
# Assumptions: One object per /begin ... /end block; characteristics use RL_<TYPE> record layouts.
def a2l_objects(path: Path) -> dict[str, tuple[int, str]]:
    """name -> (address, A2L data type)."""
    text = Path(path).read_text(errors="replace")
    out: dict[str, tuple[int, str]] = {}
    for m in re.finditer(r"/begin MEASUREMENT\s+(\S+)\s+\"[^\"]*\"\s+(\w+).*?ECU_ADDRESS\s+(0x[0-9A-Fa-f]+)",
                         text, re.S):
        out[m.group(1)] = (int(m.group(3), 16), m.group(2))
    for m in re.finditer(r"/begin CHARACTERISTIC\s+(\S+)\s+\"[^\"]*\"\s+VALUE\s+(0x[0-9A-Fa-f]+)\s+RL_(\w+)", text):
        out[m.group(1)] = (int(m.group(2), 16), m.group(3))
    return out


# Reference: Req: XCP-012-5, reqs/sss/SSS-003_xcp_calibration_measurement.sdoc
def a2l_events(path: Path) -> dict[str, int]:
    """DAQ event name -> channel."""
    text = Path(path).read_text(errors="replace")
    return {m.group(1): int(m.group(2))
            for m in re.finditer(r'/begin EVENT\s+"([^"]*)"\s+"[^"]*"\s+(\d+)', text)}


@contextlib.contextmanager
def own_argv() -> Iterator[None]:
    """Hide the caller's command line: pyxcp parses sys.argv when it configures and connects."""
    argv, sys.argv = sys.argv, sys.argv[:1]
    try:
        yield
    finally:
        sys.argv = argv


class _Collector(DaqOnlinePolicy):
    """Keeps every DAQ packet with the machine time it arrived at."""

    def __init__(self, daqs: list[DaqList], clock: Callable[[], float]):
        super().__init__(daqs)
        self.clock, self.samples, self.lock = clock, [], threading.Lock()

    def on_daq_list(self, daq_list: int, timestamp0: int, timestamp1: int, payload: list) -> None:
        with self.lock:
            self.samples.append([round(self.clock(), 3), list(payload)])


class XcpLink:
    """pyxcp master on the Session's CAN interface, driven in machine time."""

    def __init__(self, session: Any, a2l: Path, cro: int, dto: int, budget_ms: float = 2000):
        self.s, self.objects, self.budget = session, a2l_objects(a2l), budget_ms
        self.events = a2l_events(a2l)
        self.cro, self.dto = cro, dto
        self.master: Master | None = None
        self.collector: _Collector | None = None
        with own_argv():
            self.app = create_application_from_config({"Transport": {"CAN": {
                "interface": "socketcan", "channel": session.can_if,
                "can_id_master": cro, "can_id_slave": dto}}}, log_level=logging.WARNING)
        # pyxcp builds a global application from sys.argv when none is set (also from worker
        # threads, outside own_argv); make this configuration the global one
        pyxcp.config.application = self.app

    def run(self, fn: Callable[[], Any], budget_ms: float | None = None) -> Any:
        """Call fn on a worker thread while the machine steps; return its result or raise."""
        box: dict[str, Any] = {}

        def work() -> None:
            try:
                box["value"] = fn()
            except Exception as err:  # pylint: disable=broad-except
                box["error"] = err
        th = threading.Thread(target=work, daemon=True)
        th.start()
        end = self.s.now_ms + (budget_ms or self.budget)
        while th.is_alive() and self.s.now_ms < end:
            self.s.step_to(self.s.now_ms + 1)
            th.join(0.001)
        th.join(5)
        if th.is_alive():
            raise TimeoutError(f"XCP call did not finish within {budget_ms or self.budget} ms of machine time")
        if "error" in box:
            raise box["error"]
        return box.get("value")

    def connect(self, daq_names: list[str] | None = None, event: int | str = 0) -> dict[str, Any]:
        """CONNECT (and prepare one DAQ list on event for daq_names); return the slave's answer.

        event is a channel number, or an event name of the A2L such as "event_10ms" (XCP-012-5).
        """
        if isinstance(event, str):
            event = self.events[event]
        policy = None
        if daq_names:
            meas = [(n, self.objects[n][0], 0, TYPES[self.objects[n][1]][0]) for n in daq_names]
            daq = DaqList(name="verify", event_num=event, stim=False, enable_timestamps=False,
                          measurements=meas, priority=0, prescaler=1)
            self.collector = policy = _Collector([daq], lambda: self.s.now_ms)
        with own_argv():
            self.master = Master("can", config=self.app, policy=policy)
        self.master.__enter__()
        resp = self.run(self.master.connect)
        return {"max_cto": resp.maxCto, "max_dto": resp.maxDto,
                "byte_order": str(resp.commModeBasic.byteOrder)}

    def upload(self, name: str) -> Any:
        """SHORT_UPLOAD of one A2L object, decoded."""
        addr, typ = self.objects[name]
        fmt = TYPES[typ][1]
        raw = self.run(lambda: self.master.shortUpload(struct.calcsize(fmt), addr))
        return struct.unpack(fmt, bytes(raw))[0]

    def download(self, name: str, value: Any) -> None:
        """SET_MTA and DOWNLOAD of one A2L object."""
        addr, typ = self.objects[name]
        data = struct.pack(TYPES[typ][1], value)
        self.run(lambda: (self.master.setMta(addr), self.master.download(data)))

    # Purpose: Measure while the plant changes: SIL drives land at fixed machine times in the capture.
    # Rationale: The vendor and model XCP servers take different times to set DAQ up, so a stimulus
    #   tied to the capture start would come at different machine times; an absolute time keeps it
    #   the same on both ELFs.
    # Constraints: A drive whose time has already passed when measuring starts is applied at once.
    # Reference: plans/20261223_141016_vendor-example-full-verification-reports.md
    def daq(self, ms: float, drives: list[dict[str, Any]] | None = None) -> list[dict[str, Any]]:
        """Run the prepared DAQ list for ms of machine time, applying drives at their t_ms;
        return samples {"t_ms", name: value}."""
        self.collector.samples.clear()
        self.run(self.collector.setup)
        # pyxcp packs the entries largest first; its headers give the order of each packet
        names = [h[0] for h in self.collector.daq_lists[0].headers]
        self.run(self.collector.start)
        end = self.s.now_ms + ms
        for d in sorted(drives or [], key=lambda d: d["t_ms"]):
            self.s.step_to(min(max(self.s.now_ms, d["t_ms"]), end))
            self.s.drive(d["id"], d.get("value"), d.get("mv"))
        self.s.step_to(end)
        self.run(self.collector.stop)
        with self.collector.lock:
            return [{"t_ms": t, **dict(zip(names, vals))} for t, vals in self.collector.samples]

    def close(self) -> None:
        """DISCONNECT and release the bus."""
        if self.master is not None:
            try:
                self.run(self.master.disconnect, 500)
            except Exception:  # pylint: disable=broad-except
                pass
            self.master.__exit__(None, None, None)
            self.master = None
