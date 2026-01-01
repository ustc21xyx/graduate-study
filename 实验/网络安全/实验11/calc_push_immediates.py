#!/usr/bin/env python3
import argparse
import struct


def main() -> None:
    parser = argparse.ArgumentParser(
        description="Compute little-endian dword push immediates for building an ASCII string on the stack."
    )
    parser.add_argument("s", help="ASCII string (a final NUL will be appended automatically)")
    args = parser.parse_args()

    raw = args.s.encode("ascii") + b"\x00"
    pad = (-len(raw)) % 4
    raw += b"\x00" * pad

    chunks = [raw[i : i + 4] for i in range(0, len(raw), 4)]
    for c in reversed(chunks):
        val = struct.unpack("<I", c)[0]
        printable = "".join(chr(b) if 32 <= b < 127 else "." for b in c)
        print(f"push 0x{val:08x}  ; {printable!r}")


if __name__ == "__main__":
    main()

