#!/usr/bin/env python3
"""Cold-link one LTCG source graph and diagnose one function against the target.

This is the development loop for a new owner. It builds below
``build/probe/NAME``, selects the PDB contribution of ``--symbol``, masks every
link-resolved field, reports byte differences and prints a draft
``[units.NAME]`` table whose linkage targets are read from the target bytes.
Every draft binding still needs review: a symbol must name the same target
address in every unit, and local destinations must keep their offsets. Probe
output grants no exact credit; promote a unit and run the canonical replay.
"""

from __future__ import annotations

import argparse
import json
from pathlib import Path
import struct
import sys

from capstone import CS_ARCH_X86, CS_MODE_32, Cs

from linked_image import PEImage, linked_code_fields, linked_functions, map_publics
from ltcg_link import HARNESS_KIND, LINK_PROFILE, cold_link
from toolchain import ToolchainError


ROOT = Path(__file__).resolve().parents[1]
DEFAULT_PROFILE = ["/TP", "/O2", "/Oy-", "/GL", "/GS", "/MT", "/EHsc", "/DNDEBUG", "/Isrc"]


def relative(path: Path) -> str:
    return str(path.resolve().relative_to(ROOT))


def target_image() -> PEImage:
    sys.path.insert(0, str(ROOT / "scripts"))
    from target_identity import resolve_target, verify_target

    path = resolve_target()
    _, problems = verify_target(path)
    if problems:
        raise ValueError("target identity mismatch: " + "; ".join(problems))
    return PEImage(path)


def disassemble(code: bytes, address: int) -> list[str]:
    decoder = Cs(CS_ARCH_X86, CS_MODE_32)
    return [f"{item.address:08X}  {item.bytes.hex():<20} {item.mnemonic} {item.op_str}"
            for item in decoder.disasm(code, address)]


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("source", type=Path)
    parser.add_argument("--name", required=True, help="unit/probe name (build/probe/NAME)")
    parser.add_argument("--entry", required=True, help="LTCG entry symbol (source spelling)")
    parser.add_argument("--symbol", required=True, help="decorated symbol of the compared function")
    parser.add_argument("--target", required=True, type=lambda value: int(value, 0))
    parser.add_argument("--size", type=lambda value: int(value, 0), help="target extent (default: candidate size)")
    parser.add_argument("--support", action="append", default=[], type=Path)
    parser.add_argument("--normal-support", action="append", default=[], type=Path)
    parser.add_argument("--profile", help="space-separated compiler switches")
    parser.add_argument("--disasm", action="store_true", help="print both disassemblies")
    parser.add_argument("--json", action="store_true")
    args = parser.parse_args()
    profile = args.profile.split() if args.profile else list(DEFAULT_PROFILE)
    directory = ROOT / "build" / "probe" / args.name
    try:
        linked = cold_link(args.source, directory, args.entry, profile,
                           args.support, args.normal_support)
        functions = linked_functions(linked["image"], linked["map"], linked["pdb"])["functions"]
        selected = [item for item in functions if item["symbol"] == args.symbol]
        if len(selected) != 1:
            names = sorted(str(item["symbol"]) for item in functions)
            raise ValueError(f"expected one contribution for {args.symbol}, found {len(selected)}; "
                             f"linked functions: {names}")
        function = selected[0]
        candidate_image = PEImage(linked["image"])
        publics = map_publics(linked["map"])
        candidate_address = int(str(function["address"]), 0)
        candidate_size = int(function["size"])
        size = args.size or candidate_size
        target = target_image()
        original = target.read_address(args.target, size)
        candidate = candidate_image.read_address(candidate_address, candidate_size)
        report = linked_code_fields(candidate_image, publics, candidate_address, candidate_size)
        by_address: dict[int, list[str]] = {}
        for public in publics:
            by_address.setdefault(int(public["address"]), []).append(str(public["symbol"]))
        aliases = {anchor: symbol for symbol, anchor in linked["anchor_bindings"].items()}
        masked: set[int] = set()
        drafts = []
        for field in report["fields"]:
            offset, width = int(field["offset"]), int(field["width"])
            masked.update(range(offset, offset + width))
            destination = int(field["candidate_target"])
            local = candidate_address <= destination < candidate_address + candidate_size
            names = sorted({aliases.get(name, name) for name in by_address.get(destination, [])})
            symbol_base = destination
            if not names and not local:
                # Field points inside a symbol (struct member / array element).
                below = [address for address in by_address if address <= destination]
                if below:
                    symbol_base = max(below)
                    names = sorted({aliases.get(name, name) for name in by_address[symbol_base]})
            addend = destination - symbol_base
            if offset + width <= size:
                raw = original[offset:offset + width]
                if field["type"] == "DIR32":
                    target_value = struct.unpack("<I", raw)[0]
                else:
                    displacement = int.from_bytes(raw, "little", signed=True)
                    target_value = args.target + int(field["instruction_end"]) + displacement
            else:
                target_value = None
            row = {"offset": offset, "type": field["type"], "local": local,
                   "symbol": names[0] if len(names) == 1 else names, "addend": addend,
                   "candidate": destination,
                   "target": None if target_value is None else target_value - (0 if local else addend)}
            drafts.append(row)
        differences = [offset for offset in range(min(size, candidate_size))
                       if offset not in masked and candidate[offset] != original[offset]]
        result = {
            "name": args.name,
            "symbol": args.symbol,
            "candidate_size": candidate_size,
            "target_size": size,
            "size_equal": candidate_size == size,
            "masked_differences": len(differences) + abs(candidate_size - size),
            "first_differences": [f"0x{offset:X}" for offset in differences[:24]],
            "decoded_bytes": report["decoded_bytes"],
            "normalization_complete": report["normalization_complete"],
            "fields": drafts,
            "unresolved": linked["unresolved_symbols"],
        }
        if args.json:
            print(json.dumps(result, indent=2))
        else:
            verdict = "MATCH (masked)" if result["masked_differences"] == 0 else "MISMATCH"
            print(f"{verdict}: {args.symbol} candidate={candidate_size:#x} target={size:#x} "
                  f"diff_bytes={result['masked_differences']} fields={len(drafts)}")
            if differences:
                print("first differing offsets:", ", ".join(result["first_differences"]))
            print()
            print(f"[units.{args.name}]")
            print('artifact_kind = "linked-pe"')
            print(f'source = "{relative(args.source)}"')
            if args.support:
                print("support_sources = " + json.dumps([relative(path) for path in args.support]))
            if args.normal_support:
                print("normal_support_sources = " + json.dumps([relative(path) for path in args.normal_support]))
            print("profile = " + json.dumps(profile))
            print(f'entry_symbol = "{args.entry}"')
            print(f'output_dir = "build/match/{args.name}"')
            print("link_profile = " + json.dumps(LINK_PROFILE))
            print(f'harness = "{HARNESS_KIND}"')
            print('functions = ["TODO"]')
            print(f'symbol = "{args.symbol}"')
            print(f"target_address = 0x{args.target:08X}")
            print(f"size = {size}")
            print("linkages = [")
            for row in drafts:
                target_text = "None" if row["target"] is None else f"0x{row['target']:08X}"
                if row["local"]:
                    print(f'  {{ offset = 0x{row["offset"]:X}, type = "{row["type"]}", local = true, '
                          f'target = {target_text} }},')
                else:
                    addend = f', addend = 0x{row["addend"]:X}' if row["addend"] else ""
                    print(f'  {{ offset = 0x{row["offset"]:X}, type = "{row["type"]}", '
                          f'symbol = {json.dumps(row["symbol"])}, target = {target_text}{addend} }},')
            print("]")
        if args.disasm:
            print("\n; candidate")
            print("\n".join(disassemble(candidate, candidate_address)))
            print("\n; target")
            print("\n".join(disassemble(original, args.target)))
        return 0 if result["masked_differences"] == 0 else 1
    except (OSError, KeyError, ValueError, ToolchainError) as error:
        print(f"error: {error}", file=sys.stderr)
        return 2


if __name__ == "__main__":
    raise SystemExit(main())
