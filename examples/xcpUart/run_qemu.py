#!/usr/bin/env python3
"""Run xcpUart.elf in QEMU with LINFlexD_1 on a socat virtual serial port.

socat makes a pty pair with fixed links: QEMU opens <dir>/target, and an XCP
client (xcp-client, xcp_tools) opens <dir>/host at 115200 8N1.

    ./run_qemu.py                 # until Ctrl-C
    ./run_qemu.py --sil           # also expose the SIL socket at <dir>/sil
    xcp-client --serial /tmp/xcpUart/host ...
"""
# Purpose: Give XCP-over-UART tests a stable serial device path.
# Rationale: A socat pty pair keeps the same link names every run, unlike
#   QEMU's own -serial pty, whose /dev/pts number changes.
# Reference: plans/20261223_181220_xcpuart-example-virtual-serial.md
import argparse
import contextlib
import os
import shutil
import signal
import subprocess
import sys
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
ELF = HERE / "xcpUart.elf"
MODEL = HERE / "xcpUart.slx"
QEMU = "/opt/e200-toolchain/bin/qemu-system-e200"


def fail(msg):
    sys.exit(f"run_qemu: {msg}")


def check_elf(elf):
    if not elf.exists():
        fail(f"{elf} not found; build xcpUart.slx first (slbuild('xcpUart')).")
    if MODEL.exists() and elf.stat().st_mtime < MODEL.stat().st_mtime:
        fail(f"{elf.name} is older than {MODEL.name}; rebuild with slbuild('xcpUart').")


def claim(link):
    """Remove a dangling link; refuse one whose pty is still open."""
    if link.is_symlink():
        if link.exists():
            fail(f"{link} is in use by a running socat; stop it or use --dir.")
        link.unlink()


def wait_for(paths, timeout=5.0):
    end = time.time() + timeout
    while not all(p.exists() for p in paths):
        if time.time() > end:
            fail(f"timed out waiting for {', '.join(map(str, paths))}")
        time.sleep(0.05)


@contextlib.contextmanager
def virtual_board(directory, elf=ELF, sil=False, log=None):
    """Start socat and QEMU; yield (host_link, sil_socket or None)."""
    if not shutil.which("socat"):
        fail("socat not found (apt install socat).")
    check_elf(elf)
    directory.mkdir(parents=True, exist_ok=True)
    target, host, sock = directory / "target", directory / "host", directory / "sil"
    for link in (target, host):
        claim(link)
    out = log or subprocess.DEVNULL
    procs = [subprocess.Popen(
        ["socat", f"pty,raw,echo=0,link={target}", f"pty,raw,echo=0,link={host}"],
        stdout=out, stderr=out)]
    try:
        wait_for([target, host])
        machine = "devkit-mpc5744p,ext-12v=on"
        cmd = [QEMU, "-display", "none", "-monitor", "none",
               "-chardev", f"serial,id=xcp,path={target}",
               "-serial", "null", "-serial", "chardev:xcp"]
        if sil:
            with contextlib.suppress(FileNotFoundError):
                sock.unlink()
            machine += ",sil=sil"
            cmd += ["-chardev", f"socket,id=sil,path={sock},server=on,wait=off"]
        cmd += ["-M", machine, "-kernel", str(elf)]
        procs.append(subprocess.Popen(cmd, stdout=out, stderr=out))
        if sil:
            wait_for([sock])
        yield host, (sock if sil else None)
    finally:
        for p in reversed(procs):
            p.terminate()
        for p in reversed(procs):
            try:
                p.wait(timeout=3)
            except subprocess.TimeoutExpired:
                p.kill()


def main():
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--dir", type=Path, default=Path("/tmp/xcpUart"),
                    help="folder for the target/host links (default /tmp/xcpUart)")
    ap.add_argument("--elf", type=Path, default=ELF)
    ap.add_argument("--sil", action="store_true", help="expose the SIL harness socket")
    a = ap.parse_args()
    with virtual_board(a.dir, a.elf, a.sil, log=sys.stderr) as (host, sock):
        print(f"XCP serial port: {host} (115200 8N1)", flush=True)
        if sock:
            print(f"SIL socket:      {sock}", flush=True)
        print("Ctrl-C to stop.", flush=True)
        with contextlib.suppress(KeyboardInterrupt):
            signal.pause()


if __name__ == "__main__":
    main()
