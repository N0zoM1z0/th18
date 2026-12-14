#!/usr/bin/env python3
"""Replay one canonical MSVC 14.28 linked-PE function against the TH18 target.

The candidate extent is the PDB section contribution owned by the declared
object. Every link-resolved field (PE base relocation or decoded external
REL8/16/32 control transfer) must match the manifest's exhaustive linkage list
exactly; each field is checked against the linker map, rewritten to the
reviewed target value, and then every byte is compared.
"""

from __future__ import annotations

import argparse
import hashlib
import json
from pathlib import Path
import struct
import tomllib

from linked_image import (
    PEImage,
    linked_code_fields,
    linked_functions,
    map_publics,
    static_owner_selector,
    static_linkage_address,
    verify_capstone,
)
from ltcg_link import ANCHOR_PREFIX
import match_units


ROOT = Path(__file__).resolve().parents[1]
TOOLS_LOCK = ROOT / "config" / "tools.lock.toml"
FIELD_WIDTHS = match_units.FIELD_WIDTHS


def verified_target() -> PEImage:
    with match_units.TARGET.open("rb") as stream:
        expected = tomllib.load(stream)["target"]
    path = ROOT / "resources" / str(expected["filename"])
    data = path.read_bytes()
    digest = hashlib.sha256(data).hexdigest()
    if len(data) != int(expected["size"]) or digest != str(expected["sha256"]):
        raise ValueError(f"target identity mismatch: size={len(data)} sha256={digest}")
    return PEImage(path)


def anchor_aliases(path: Path) -> dict[str, str]:
    if not path.exists():
        return {}
    aliases: dict[str, str] = {}
    for line in path.read_text(encoding="ascii").splitlines():
        prefix = "/alternatename:"
        if not line.lower().startswith(prefix):
            raise ValueError("linked alias response contains an unsupported directive")
        pair = line[len(prefix):]
        if pair.count("=") != 1:
            raise ValueError("linked alias response contains an invalid binding")
        source, anchor = pair.split("=", 1)
        if not source or not anchor.startswith(ANCHOR_PREFIX):
            raise ValueError("linked alias response contains an invalid anchor binding")
        if aliases.setdefault(source, anchor) != anchor:
            raise ValueError(f"linked symbol {source!r} has multiple anchor bindings")
    if len(set(aliases.values())) != len(aliases):
        raise ValueError("linked alias response reuses a diagnostic anchor")
    return aliases


def expected_fields(unit: dict[str, object]) -> list[dict[str, object]]:
    result = []
    for raw in unit["linkages"]:
        local = bool(raw.get("local", False))
        result.append({
            "offset": int(raw["offset"]),
            "width": FIELD_WIDTHS[str(raw["type"])],
            "type": str(raw["type"]),
            "symbol": "<local>" if local else str(raw["symbol"]),
            "local": local,
            "target": int(raw["target"]),
            "addend": int(raw.get("addend", 0)),
            "static_source": raw.get("static_source"),
        })
    return sorted(result, key=lambda row: (int(row["offset"]), str(row["type"])))


def require_decode_coverage(report: dict[str, object], spans: list[dict[str, int]], size: int) -> None:
    if report["normalization_complete"]:
        if spans:
            raise ValueError("unit declares data spans despite complete instruction decoding")
        return
    covered = set(range(int(report["decoded_bytes"])))
    for field in report["fields"]:
        if field["type"] == "DIR32":
            covered.update(range(int(field["offset"]), int(field["offset"]) + 4))
    for span in spans:
        if int(span["offset"]) < int(report["decoded_bytes"]):
            raise ValueError("data spans overlap the decoded instruction extent")
        covered.update(range(int(span["offset"]), int(span["offset"]) + int(span["width"])))
    if not set(range(size)).issubset(covered):
        raise ValueError("PE fields and declared data spans do not cover the undecoded tail")


def pack_value(code: bytearray, field: dict[str, object], instruction_end: int | None,
               target_address: int) -> int:
    width = int(field["width"])
    destination = int(field["target"]) + int(field["addend"])
    offset = int(field["offset"])
    if field["type"] == "DIR32":
        if not 0 <= destination <= 0xFFFFFFFF:
            raise ValueError("DIR32 replay value leaves the 32-bit address space")
        code[offset:offset + 4] = destination.to_bytes(4, "little")
        return destination
    if instruction_end is None:
        raise ValueError(f"{field['type']} field lacks a decoded instruction end")
    encoded = destination - (target_address + instruction_end)
    limit = 1 << (width * 8 - 1)
    if not -limit <= encoded < limit:
        raise ValueError(f"{field['type']} replay displacement is out of range")
    code[offset:offset + width] = encoded.to_bytes(width, "little", signed=True)
    return encoded


def compare_unit(name: str, manifest: dict[str, object] | None = None) -> dict[str, object]:
    manifest = match_units.load(manifest)
    units = manifest["units"]
    if name not in units:
        raise ValueError(f"unknown match unit {name!r}")
    unit = units[name]
    with TOOLS_LOCK.open("rb") as stream:
        decoder = verify_capstone(tomllib.load(stream)["capstone"])
    static_owner = static_owner_selector(unit)
    directory = match_units.build_path(unit["output_dir"], "linked output directory")
    image_path, map_path, pdb_path = (directory / f"source.{suffix}" for suffix in ("exe", "map", "pdb"))
    linked = linked_functions(image_path, map_path, pdb_path, static_owner=static_owner)
    owner = match_units.expected_object(unit)
    matches = [
        function for function in linked["functions"]
        if function["symbol"] == unit["symbol"]
        and str(function["pdb_object"]).replace("\\", "/").rsplit("/", 1)[-1].lower() == owner.lower()
    ]
    if len(matches) != 1:
        raise ValueError(f"expected one PDB contribution of {unit['symbol']!r} owned by {owner}, "
                         f"found {len(matches)}")
    function = matches[0]
    size = int(unit["size"])
    if int(function["size"]) != size:
        raise ValueError(f"PDB contribution size {int(function['size']):#x} differs from manifest {size:#x}")

    candidate_image = PEImage(image_path)
    candidate_address = int(str(function["address"]), 0)
    publics = map_publics(map_path)
    expected = expected_fields(unit)
    spans = sorted(({"offset": int(span["offset"]), "width": int(span["width"])}
                    for span in unit.get("data_spans", [])), key=lambda row: row["offset"])
    report = linked_code_fields(candidate_image, publics, candidate_address, size,
                                min((span["offset"] for span in spans), default=None))
    require_decode_coverage(report, spans, size)
    actual = {(int(row["offset"]), str(row["type"]), int(row["width"])): row for row in report["fields"]}
    expected_keys = [(int(row["offset"]), str(row["type"]), int(row["width"])) for row in expected]
    if sorted(actual) != expected_keys:
        raise ValueError(f"linked fields differ from manifest: actual={sorted(actual)!r} "
                         f"expected={expected_keys!r}")

    public_addresses: dict[str, set[int]] = {}
    for public in publics:
        public_addresses.setdefault(str(public["symbol"]), set()).add(int(public["address"]))
    aliases = anchor_aliases(directory / "link-aliases.rsp")
    candidate = bytearray(candidate_image.read_address(candidate_address, size))
    target_address = int(unit["target_address"])
    replayed = []
    for field in expected:
        key = (int(field["offset"]), str(field["type"]), int(field["width"]))
        observed = actual[key]
        resolved = int(observed["candidate_target"]) - int(field["addend"])
        if field["local"]:
            candidate_offset = resolved - candidate_address
            target_offset = int(field["target"]) - target_address
            if not 0 <= candidate_offset < size or not 0 <= target_offset < size:
                raise ValueError(f"local field {key!r} leaves its contribution")
            if candidate_offset != target_offset:
                raise ValueError(f"local field {key!r} changes its destination offset: "
                                 f"candidate={candidate_offset:#x} target={target_offset:#x}")
            linked_symbol = "<local>"
        else:
            semantic = str(field["symbol"])
            linked_symbol = aliases.get(semantic, semantic)
            if semantic.startswith(ANCHOR_PREFIX):
                raise ValueError("manifest cannot name a diagnostic anchor directly")
            if field["static_source"] is not None:
                if linked_symbol != semantic:
                    raise ValueError("static linkage cannot use a diagnostic alias")
                producer = match_units.expected_object(dict(unit, pdb_source=field["static_source"]))
                addresses = {static_linkage_address(candidate_image, map_path, pdb_path,
                                                    semantic, producer)}
            else:
                addresses = public_addresses.get(linked_symbol, set())
            if addresses != {resolved}:
                raise ValueError(f"linked field {key!r} does not resolve uniquely through {semantic!r}: "
                                 f"publics={sorted(map(hex, addresses))} expected={resolved:#x}")
        encoded = pack_value(candidate, field, observed["instruction_end"], target_address)
        mask = (1 << (int(field["width"]) * 8)) - 1
        replayed.append({
            "offset": f"0x{int(field['offset']):X}", "type": field["type"],
            "symbol": field["symbol"], "linked_symbol": linked_symbol,
            "candidate_target": f"0x{int(observed['candidate_target']):08X}",
            "target": f"0x{int(field['target']):08X}", "addend": int(field["addend"]),
            "target_encoded_value": f"0x{encoded & mask:0{int(field['width']) * 2}X}",
        })

    original = verified_target().read_address(target_address, size)
    differences = [{"offset": f"0x{offset:X}", "linked": left, "target": right}
                   for offset, (left, right) in enumerate(zip(candidate, original)) if left != right]
    return {
        "unit": name,
        "artifact_kind": "linked-pe",
        "result": "exact" if not differences else "mismatch",
        "symbol": unit["symbol"],
        "target_address": f"0x{target_address:08X}",
        "size": size,
        "matched_bytes": size - len(differences),
        "image": str(image_path.relative_to(ROOT)),
        "image_sha256": linked["image_sha256"],
        "pdb_guid": linked["pdb_guid"],
        "pdb_age": linked["pdb_age"],
        "candidate_address": f"0x{candidate_address:08X}",
        "pdb_object": function["pdb_object"],
        "decoded_bytes": report["decoded_bytes"],
        "normalization_complete": report["normalization_complete"],
        "data_spans": spans,
        "linkages": replayed,
        "raw_equal": bytes(candidate_image.read_address(candidate_address, size)) == original,
        "first_differences": differences[:32],
        "capstone_version": decoder["version"],
    }


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--unit", required=True)
    args = parser.parse_args()
    try:
        report = compare_unit(args.unit)
    except (OSError, KeyError, TypeError, ValueError, struct.error, tomllib.TOMLDecodeError) as error:
        report = {"unit": args.unit, "result": "error", "error": str(error)}
    print(json.dumps(report, indent=2, sort_keys=True))
    return 0 if report["result"] == "exact" else 1


if __name__ == "__main__":
    raise SystemExit(main())
