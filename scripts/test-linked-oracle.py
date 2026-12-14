#!/usr/bin/env python3
"""Negative controls for the linked-PE comparator and the unit-graph loader.

Uses an already-built canonical unit (default: file-stream-close; build it with
scripts/replay-exact-units.py first). Each mutation of its manifest must turn
the exact result into a mismatch or a rejection.
"""

from __future__ import annotations

import argparse
import copy
import importlib.util
from pathlib import Path
import sys
import tomllib

import match_units

ROOT = Path(__file__).resolve().parents[1]


def comparator():
    spec = importlib.util.spec_from_file_location("compare_linked", ROOT / "scripts" / "compare-linked-function.py")
    module = importlib.util.module_from_spec(spec)
    assert spec.loader is not None
    spec.loader.exec_module(module)
    return module


def outcome(module, name: str, manifest: dict[str, object]) -> str:
    try:
        return str(module.compare_unit(name, manifest)["result"])
    except (KeyError, TypeError, ValueError) as error:
        return f"rejected: {error}"


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--unit", default="file-stream-close")
    args = parser.parse_args()
    with match_units.MANIFEST.open("rb") as stream:
        base = tomllib.load(stream)
    module = comparator()
    name = args.unit
    if outcome(module, name, copy.deepcopy(base)) != "exact":
        print(f"error: {name} is not exact as built; replay it first", file=sys.stderr)
        return 1
    dir32 = next(index for index, row in enumerate(base["units"][name]["linkages"]) if row["type"] == "DIR32")

    def mutate(edit):
        manifest = copy.deepcopy(base)
        edit(manifest["units"][name])
        return manifest

    cases = {
        "shifted DIR32 target": mutate(lambda unit: unit["linkages"][dir32].update(target=unit["linkages"][dir32]["target"] + 4)),
        "changed addend": mutate(lambda unit: unit["linkages"][dir32].update(addend=unit["linkages"][dir32].get("addend", 0) + 4)),
        "wrong symbol": mutate(lambda unit: unit["linkages"][dir32].update(symbol="__imp__NoSuchImport@4")),
        "dropped field": mutate(lambda unit: unit["linkages"].pop(dir32)),
        "short extent": mutate(lambda unit: unit.update(size=unit["size"] - 1)),
        "moved target": mutate(lambda unit: unit.update(target_address=unit["target_address"] + 0x10)),
    }
    # A compiler EH label is not a public symbol. Its opt-in qualified
    # linkage must reject missing qualification and incorrect producers.
    for index, field in enumerate(base["units"][name]["linkages"]):
        if "static_source" not in field:
            continue
        cases["unqualified static linkage"] = mutate(
            lambda unit, i=index: unit["linkages"][i].pop("static_source"))
        other_sources = [source for source in
                         [base["units"][name]["source"],
                          *base["units"][name].get("support_sources", [])]
                         if source != field["static_source"]]
        if other_sources:
            cases["wrong static producer"] = mutate(
                lambda unit, i=index, source=other_sources[0]:
                unit["linkages"][i].update(static_source=source))
        break
    failures = 0
    for label, manifest in cases.items():
        result = outcome(module, name, manifest)
        ok = result != "exact"
        failures += not ok
        print(f"{'ok  ' if ok else 'FAIL'} {label}: {result[:110]}")

    # One symbol may not bind two target addresses across canonical units.
    manifest = copy.deepcopy(base)
    clone = copy.deepcopy(manifest["units"][name])
    clone["target_address"] = 0x00401000
    clone["linkages"][dir32]["target"] += 0x100
    manifest["units"][name + "-conflict"] = clone
    try:
        match_units.load(manifest)
        failures += 1
        print("FAIL conflicting symbol binding was accepted")
    except ValueError as error:
        print(f"ok   conflicting symbol binding: rejected: {str(error)[:90]}")
    print("all negative controls rejected" if not failures else f"{failures} controls passed wrongly")
    return 1 if failures else 0


if __name__ == "__main__":
    raise SystemExit(main())
