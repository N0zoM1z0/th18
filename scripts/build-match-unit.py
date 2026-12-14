#!/usr/bin/env python3
"""Validate the match-unit graph or cold-build one canonical TH18 unit."""

from __future__ import annotations

import argparse
from collections import Counter
from pathlib import Path
import sys
import tomllib

from ltcg_link import cold_link
import match_units
from toolchain import ToolchainError


ROOT = Path(__file__).resolve().parents[1]


def build(unit: dict[str, object]) -> dict[str, object]:
    return cold_link(
        ROOT / str(unit["source"]),
        ROOT / str(unit["output_dir"]),
        str(unit["entry_symbol"]),
        list(unit["profile"]),
        [ROOT / str(value) for value in unit.get("support_sources", [])],
        [ROOT / str(value) for value in unit.get("normal_support_sources", [])],
    )


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--check", action="store_true", help="validate config/match-units.toml")
    parser.add_argument("--unit", help="cold-build this unit's graph")
    args = parser.parse_args()
    if not args.check and args.unit is None:
        parser.error("one of --check or --unit is required")
    try:
        units = match_units.load()["units"]
        if args.check:
            exact = sum(not unit.get("candidate") for unit in units.values())
            groups = Counter(match_units.build_group(unit) for unit in units.values())
            print(f"match-unit graph OK: {len(units)} units ({exact} canonical, "
                  f"{len(units) - exact} candidate), {len(groups)} build graphs")
            return 0
        if args.unit not in units:
            raise ValueError(f"unknown match unit: {args.unit}")
        linked = build(units[args.unit])
        print(f"built {args.unit}: {Path(linked['image']).relative_to(ROOT)} + map/PDB")
        return 0
    except (OSError, KeyError, TypeError, ValueError, ToolchainError, tomllib.TOMLDecodeError) as error:
        print(f"error: match-unit build failed: {error}", file=sys.stderr)
        return 1


if __name__ == "__main__":
    raise SystemExit(main())
