#!/usr/bin/env python3
"""Cold-build the selected units' graphs once each and replay their comparisons.

Select owners explicitly with ``--unit`` or ``--source``. Units that share one
complete build graph share one cold artifact. Omitting selectors replays every
canonical unit, which is only appropriate for an explicit cohort request.
"""

from __future__ import annotations

import argparse
from collections import defaultdict
import importlib.util
import json
from pathlib import Path
import sys
import tomllib

import match_units
from toolchain import ToolchainError


ROOT = Path(__file__).resolve().parents[1]


def load_script(name: str):
    spec = importlib.util.spec_from_file_location(name.replace("-", "_"), ROOT / "scripts" / f"{name}.py")
    module = importlib.util.module_from_spec(spec)
    assert spec.loader is not None
    spec.loader.exec_module(module)
    return module


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    selection = parser.add_mutually_exclusive_group()
    selection.add_argument("--unit", action="append", default=[])
    selection.add_argument("--source", action="append", default=[])
    parser.add_argument("--json", action="store_true")
    args = parser.parse_args()
    builder = load_script("build-match-unit")
    comparator = load_script("compare-linked-function")
    try:
        units = match_units.load()["units"]
        canonical = {name: unit for name, unit in units.items() if not unit.get("candidate")}
        if args.unit:
            unknown = sorted(set(args.unit) - set(units))
            if unknown:
                raise ValueError(f"unknown units: {', '.join(unknown)}")
            selected = sorted(set(args.unit))
        elif args.source:
            selected = sorted(name for name, unit in canonical.items() if unit["source"] in set(args.source))
            if not selected:
                raise ValueError("no canonical unit uses the selected sources")
        else:
            selected = sorted(canonical)
        graphs: dict[tuple[object, ...], list[str]] = defaultdict(list)
        for name in selected:
            graphs[match_units.build_group(units[name])].append(name)
        results = []
        for names in graphs.values():
            builder.build(units[names[0]])
            for name in names:
                try:
                    results.append(comparator.compare_unit(name))
                except (KeyError, TypeError, ValueError) as error:
                    results.append({"unit": name, "result": "error", "error": str(error)})
    except (OSError, KeyError, TypeError, ValueError, ToolchainError, tomllib.TOMLDecodeError) as error:
        print(f"error: replay failed: {error}", file=sys.stderr)
        return 1
    exact = [row for row in results if row["result"] == "exact"]
    if args.json:
        print(json.dumps({"graphs": len(graphs), "units": results}, indent=2, sort_keys=True))
    else:
        for row in results:
            detail = row.get("error") or f"{row['matched_bytes']}/{row['size']} bytes, " \
                                         f"{len(row['linkages'])} fields"
            print(f"{row['result']:<8} {row['unit']}: {detail}")
        print(f"{len(exact)}/{len(results)} exact across {len(graphs)} cold build graphs")
    return 0 if len(exact) == len(results) else 1


if __name__ == "__main__":
    raise SystemExit(main())
