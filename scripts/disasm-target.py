#!/usr/bin/env python3
"""Disassemble target code by address, defaulting to the ledger extent."""

from __future__ import annotations

import argparse
import csv
from pathlib import Path
import sys

from capstone import CS_ARCH_X86, CS_MODE_32, Cs

from target_identity import load_manifest, pe_bytes_at, resolve_target, verify_target


ROOT = Path(__file__).resolve().parents[1]


def ledger_size(address: int) -> int | None:
    with (ROOT / "config" / "functions.csv").open(newline="", encoding="utf-8") as stream:
        for row in csv.DictReader(stream):
            if int(row["address"], 0) == address:
                return int(row["size"], 0)
    return None


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("address", type=lambda value: int(value, 0))
    parser.add_argument("size", nargs="?", type=lambda value: int(value, 0))
    parser.add_argument("--bytes", action="store_true", help="show instruction bytes")
    args = parser.parse_args()
    path = resolve_target()
    _, problems = verify_target(path)
    if problems:
        print("target identity mismatch; run scripts/verify-target.py", file=sys.stderr)
        return 1
    size = args.size or ledger_size(args.address)
    if size is None:
        print("no ledger extent for this address; pass a size", file=sys.stderr)
        return 1
    code = pe_bytes_at(path.read_bytes(), args.address, size)
    decoder = Cs(CS_ARCH_X86, CS_MODE_32)
    end = args.address
    for instruction in decoder.disasm(code, args.address):
        raw = f"{instruction.bytes.hex():<24} " if args.bytes else ""
        print(f"{instruction.address:08X}  {raw}{instruction.mnemonic} {instruction.op_str}")
        end = instruction.address + instruction.size
    if end != args.address + size:
        print(f"; decoding stopped at {end:#010x}, extent ends {args.address + size:#010x}")
    _ = load_manifest
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
