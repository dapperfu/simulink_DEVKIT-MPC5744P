#!/usr/bin/env python3
"""One QEMU devkit-mpc5744p run of one ELF in lockstep, driven by the SIL harness and a debugger.

Reference: plans/20261223_141016_vendor-example-full-verification-reports.md

A Session starts QEMU with the SIL harness socket, a TCP gdbstub and (optionally) one SocketCAN
interface. Time only advances through step_to(); at any boundary the caller may drive or sample a
board signal (SIL), run lldb commands against the stopped machine (gdb-remote), or send a CAN frame
with cansend. Every OBSERVE edge and every CAN frame seen on the interface is kept with its machine
time in ms, and candump writes its own log of the same interface as a separate artifact.

Tools come from the environment, else this workstation's defaults: DK_QEMU, DK_QEMU_SRC (QEMU tree
with scripts/e200_sil.py and plans/devkit-mpc5744p-nets.tsv) and DK_LLDB.
"""

from __future__ import annotations

import os
import re
import select
import socket
import struct
import subprocess
import sys
import tempfile
from collections import defaultdict
from pathlib import Path
from typing import Any

DEFAULTS = {
    "DK_QEMU": "/opt/e200-toolchain/bin/qemu-system-ppc",
    "DK_QEMU_SRC": "/projects/qemu/qemu-powerpc-e200-eabi",
    "DK_LLDB": "/opt/e200-toolchain/bin/powerpc-unknown-eabi-lldb",
}
MS = 1_000_000
CAN_IF = os.environ.get("DK_CAN_IF", "vcan7")


def tool(name: str) -> Path:
    """The path of a tool from the environment or its default; fail if it is missing."""
    p = Path(os.environ.get(name, DEFAULTS[name]))
    if not p.exists():
        raise FileNotFoundError(f"{name}: {p} not found (set {name})")
    return p


sys.path.insert(0, str(tool("DK_QEMU_SRC") / "scripts"))
import e200_sil  # noqa: E402  pylint: disable=wrong-import-position,import-error
import pexpect  # noqa: E402  pylint: disable=wrong-import-position

LLDB_PROMPT = r"\(lldb\) "
ANSI = re.compile(r"\x1b\[[0-9;?]*[A-Za-z]|\x1b[78]")


# Purpose: Find a CAN interface nothing else is using.
# Rationale: Other simulations on this workstation share vcan0; a stray frame in a capture would be
#   blamed on the firmware.
# Assumptions: The vcanN interfaces exist and are up (created once as root).
def quiet_can(candidates: list[str] | None = None, listen_s: float = 0.5) -> str:
    """The first interface that carries no frame for listen_s seconds."""
    for name in candidates or [f"vcan{i}" for i in range(10)]:
        try:
            with socket.socket(socket.AF_CAN, socket.SOCK_RAW, socket.CAN_RAW) as s:
                s.bind((name,))
                if not select.select([s], [], [], listen_s)[0]:
                    return name
        except OSError:
            continue
    raise RuntimeError("no quiet CAN interface (vcan0..vcan9 all busy or missing)")


def free_port() -> int:
    """A free local TCP port for the gdbstub."""
    with socket.socket() as s:
        s.bind(("127.0.0.1", 0))
        return s.getsockname()[1]


# Purpose: Hold one lockstep QEMU machine and every observation made of it.
# Rationale: Vendor and model ELFs must be run by the same code with the same machine options, so a
#   difference in a report can only come from the firmware.
# Assumptions: The CAN interface, when given, exists, is up and is not used by another run.
# Constraints: While lldb is attached the machine is halted and SIL drive/sample still work at that
#   instant. Detaching resumes it free running until the harness steps again (50 to 1000 ms seen
#   when lldb was a new process per probe), so lldb stays attached between commands and is detached
#   just before the next step; timing comparisons use runs without probes.
# Reference: plans/20261223_141016_vendor-example-full-verification-reports.md
class Session:
    """A lockstep QEMU run of one ELF with SIL, lldb and CAN access."""

    def __init__(self, elf: Path, out_dir: Path, can_if: str = CAN_IF, quantum_ms: float = 1.0):
        self.elf, self.out, self.can_if = Path(elf), Path(out_dir), can_if
        self.quantum = int(quantum_ms * MS)
        self.out.mkdir(parents=True, exist_ok=True)
        self.tmp = tempfile.TemporaryDirectory(prefix="sil-verify-")
        self.port = free_port()
        self.edges: dict[str, list[list[Any]]] = defaultdict(list)
        self.frames: list[dict[str, Any]] = []
        self.log: list[dict[str, Any]] = []
        self.proc = self.h = self.can = self.dump = self.dbg = None
        self.t0 = 0

    def __enter__(self) -> "Session":
        d = Path(self.tmp.name)
        machine = "devkit-mpc5744p,sil=sil,sil-strict=on"
        extra: list[str] = []
        if self.can_if:
            quiet_can([self.can_if])
            machine += ",canbus0=canbus0"
            extra += ["-object", "can-bus,id=canbus0", "-object",
                      f"can-host-socketcan,id=canhost0,if={self.can_if},canbus=canbus0"]
            self.can = socket.socket(socket.AF_CAN, socket.SOCK_RAW, socket.CAN_RAW)
            self.can.setsockopt(socket.SOL_CAN_RAW, socket.CAN_RAW_RECV_OWN_MSGS, 1)
            self.can.bind((self.can_if,))
            self.can.setblocking(False)
            self.dump = subprocess.Popen(["candump", "-L", self.can_if],
                                         stdout=open(self.out / "candump.log", "w"),
                                         stderr=subprocess.DEVNULL)
        cmd = [str(tool("DK_QEMU")), "-M", machine, *extra,
               "-chardev", f"socket,id=sil,path={d / 'sil'},server=on,wait=off",
               "-gdb", f"tcp:127.0.0.1:{self.port}",
               "-icount", "shift=4,sleep=off", "-display", "none", "-monitor", "none",
               "-serial", f"file:{self.out / 'serial0.bin'}",
               "-serial", f"file:{self.out / 'serial1.bin'}",
               "-d", "unimp,guest_errors", "-D", str(self.out / "qemu.log"),
               "-kernel", str(self.elf)]
        (self.out / "command.txt").write_text(" ".join(cmd) + "\n")
        self.proc = subprocess.Popen(cmd, stderr=open(self.out / "qemu.stderr", "wb"))
        nets = tool("DK_QEMU_SRC") / "plans" / "devkit-mpc5744p-nets.tsv"
        self.h = e200_sil.Harness(str(d / "sil"), timeout=120)
        self.h.hello(mode="lockstep", quantum_ns=self.quantum, map_hash=e200_sil.map_hash(str(nets)))
        self.t0 = self.h.sync["t"]
        return self

    def __exit__(self, *exc: Any) -> None:
        if self.dbg:
            self.dbg.close(force=True)
        for c in (self.h, self.can):
            try:
                if c:
                    c.close()
            except OSError:
                pass
        for p in (self.proc, self.dump):
            if p:
                p.terminate()
                p.wait()
        self.tmp.cleanup()

    @property
    def now_ms(self) -> float:
        """Machine time since the first boundary, in ms."""
        return (self.h.sync["t"] - self.t0) / MS

    def _drain(self) -> None:
        t = self.now_ms
        while self.can is not None and select.select([self.can], [], [], 0)[0]:
            raw = self.can.recv(16)
            cid, dlc = struct.unpack("=IB", raw[:5])
            self.frames.append({"t_ms": t, "id": cid & 0x1FFFFFFF, "ext": bool(cid & 0x80000000),
                                "dlc": dlc, "data": raw[8:8 + dlc].hex()})
        for msg in self.h.events:
            for e in (msg["edges"] if msg["type"] == "EDGE_BATCH" else [msg]):
                if e.get("type", "OBSERVE") == "OBSERVE":
                    self.edges[e["id"]].append([(e["t"] - self.t0) / MS, e["value"], e.get("cause", "")])
        self.h.events.clear()

    def step_to(self, t_ms: float) -> None:
        """Run the machine to the first boundary at or after t_ms."""
        if self.now_ms < t_ms:
            self.detach()
        while self.now_ms < t_ms:
            self.h.step()
            self._drain()

    def drive(self, sig: str, value: Any = None, mv: int | None = None) -> None:
        """Drive a board signal: a level, z, or analog millivolts."""
        if mv is not None:
            self.h.drive(sig, mode="analog", mv=mv)
        else:
            self.h.drive(sig, value)
        self.log.append({"t_ms": self.now_ms, "kind": "drive", "id": sig, "value": value, "mv": mv})

    def sample(self, sig: str) -> dict[str, Any]:
        """The state of a board signal now."""
        r = self.h.sample(sig)
        self.log.append({"t_ms": self.now_ms, "kind": "sample", "id": sig, "value": r.get("value"),
                         "uv": r.get("uv")})
        return r

    def cansend(self, cid: int, data: str, ext: bool = False) -> None:
        """Send one frame on the interface with can-utils cansend."""
        ident = f"{cid:08X}" if ext else f"{cid:03X}"
        subprocess.run(["cansend", self.can_if, f"{ident}#{data}"], check=True)
        self.log.append({"t_ms": self.now_ms, "kind": "cansend", "id": cid, "ext": ext, "data": data})

    def _dbg(self, command: str, timeout: float = 60) -> str:
        self.dbg.sendline(command)
        self.dbg.expect(LLDB_PROMPT, timeout=timeout)
        return f"(lldb) {command}\n" + ANSI.sub("", self.dbg.before).replace("\r", "")

    def lldb(self, commands: list[str], timeout: float = 60) -> str:
        """Run lldb commands against the halted machine (attaching on first use); return the
        transcript. The machine stays halted until the next step_to()."""
        text = ""
        if self.dbg is None:
            self.dbg = pexpect.spawn(str(tool("DK_LLDB")), ["--no-use-colors"], encoding="utf-8",
                                     timeout=timeout, echo=False)
            self.dbg.expect(LLDB_PROMPT)
            # register blocks sit next to reserved space; a cached 256 byte line read would fault
            text += self._dbg("settings set target.process.disable-memory-cache true")
            text += self._dbg(f"target create {self.elf}")
            text += self._dbg(f"gdb-remote 127.0.0.1:{self.port}")
        for c in commands:
            text += self._dbg(c, timeout)
        self.log.append({"t_ms": self.now_ms, "kind": "lldb", "commands": commands, "out": text})
        return text

    def detach(self) -> None:
        """Let the machine go: detach lldb and leave it, so the next step follows at once."""
        if self.dbg is not None:
            self.dbg.sendline("process detach")
            self.dbg.expect(LLDB_PROMPT)
            self.dbg.close(force=True)
            self.dbg = None
