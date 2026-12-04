#!/usr/bin/env python3
"""
test_host.py - replay chrome native messaging protocol against piss.exe

usage: python3 test_host.py [path-to-piss.exe]
prints the raw bytes the host writes, so framing bugs are visible.
"""

import struct
import subprocess
import sys

HOST = sys.argv[1] if len(sys.argv) > 1 else "piss.exe"
MSG = b'{"d":"hello"}'


def frame(payload: bytes) -> bytes:
    return struct.pack("<I", len(payload)) + payload


def run():
    p = subprocess.Popen([HOST], stdin=subprocess.PIPE, stdout=subprocess.PIPE)

    p.stdin.write(frame(MSG))
    p.stdin.flush()

    # read what should be exactly: 4-byte len + payload
    hdr = p.stdout.read(4)
    if len(hdr) != 4:
        print(f"[test] host died or sent no frame header: {hdr!r}")
        return
    n = struct.unpack("<I", hdr)[0]
    print(f"[test] frame header says payload = {n} bytes")
    payload = p.stdout.read(n)
    print(f"[test] payload: {payload!r}")

    # the killer check: any EXTRA bytes beyond the declared payload?
    import os, fcntl
    fl = fcntl.fcntl(p.stdout, fcntl.F_GETFL)
    fcntl.fcntl(p.stdout, fcntl.F_SETFL, fl | os.O_NONBLOCK)
    try:
        extra = p.stdout.read() or b""
    except Exception:
        extra = b""
    if extra:
        print(f"[FAIL] {len(extra)} extra byte(s) after the declared payload:")
        print(f"       {extra!r}")
        print("       (this is why chrome aborts: debug output, newline, BOM...)")
    else:
        print("[ok] nothing extra after payload")
    p.kill()


if __name__ == "__main__":
    run()
