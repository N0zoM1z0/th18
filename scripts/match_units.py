"""Load and validate config/match-units.toml for the TH18 exact Oracles."""

from __future__ import annotations

from pathlib import Path
import tomllib

from linked_image import static_owner_selector
from ltcg_link import ANCHOR_PREFIX, HARNESS_KIND, LINK_PROFILE


ROOT = Path(__file__).resolve().parents[1]
MANIFEST = ROOT / "config" / "match-units.toml"
TARGET = ROOT / "config" / "target.toml"
FIELD_WIDTHS = {"DIR32": 4, "REL8": 1, "REL16": 2, "REL32": 4}


def build_path(raw: object, label: str) -> Path:
    path = (ROOT / str(raw)).resolve()
    try:
        path.relative_to((ROOT / "build").resolve())
    except ValueError as exc:
        raise ValueError(f"{label} must stay below build/") from exc
    return path


def repository_source(raw: object, label: str) -> Path:
    if not isinstance(raw, str) or not raw:
        raise ValueError(f"{label} must be a repository-relative path")
    path = (ROOT / raw).resolve()
    try:
        path.relative_to(ROOT)
    except ValueError as exc:
        raise ValueError(f"{label} leaves the repository") from exc
    if not path.is_file():
        raise ValueError(f"{label} does not exist: {raw}")
    return path


def expected_object(unit: dict[str, object]) -> str:
    """Object basename that must own the compared PDB contribution."""
    primary = str(unit["source"])
    owner = str(unit.get("pdb_source", primary))
    if owner == primary:
        return "source.ltcg.obj"
    supports = [str(value) for value in unit.get("support_sources", [])]
    normals = {str(value) for value in unit.get("normal_support_sources", [])}
    if owner not in supports:
        raise ValueError("pdb_source must be the primary or a support source")
    kind = "normal" if owner in normals else "ltcg"
    return f"support-{supports.index(owner):02d}-{Path(owner).stem}.{kind}.obj"


def validate_fields(name: str, unit: dict[str, object], size: int) -> None:
    fields = unit.get("linkages")
    if not isinstance(fields, list):
        raise ValueError(f"unit {name!r} lacks an exhaustive linkages list")
    occupied: set[int] = set()
    covered_data: set[int] = set()
    for field in fields:
        if not isinstance(field, dict):
            raise ValueError(f"unit {name!r} has an invalid linkage row")
        kind = str(field.get("type", ""))
        width = FIELD_WIDTHS.get(kind, 0)
        if not width or int(field.get("width", width)) != width:
            raise ValueError(f"unit {name!r} has an unsupported linkage type/width")
        local = bool(field.get("local", False))
        if local and kind != "DIR32":
            raise ValueError(f"unit {name!r} local linkage fields must be DIR32")
        offset = int(field["offset"])
        extent = set(range(offset, offset + width))
        if offset < 0 or offset + width > size or occupied & extent:
            raise ValueError(f"unit {name!r} has an invalid linkage extent at {offset:#x}")
        occupied.update(extent)
        if kind == "DIR32":
            covered_data.update(extent)
        symbol = field.get("symbol")
        if local:
            if symbol is not None or int(field.get("addend", 0)):
                raise ValueError(f"unit {name!r} local fields cannot name a symbol/addend")
        elif not isinstance(symbol, str) or not symbol or symbol.startswith(ANCHOR_PREFIX):
            raise ValueError(f"unit {name!r} has an invalid linkage symbol")
        if "static_source" in field:
            source = field["static_source"]
            if (local or kind != "DIR32" or int(field.get("addend", 0))
                    or not isinstance(source, str)
                    or source not in [unit["source"], *unit.get("support_sources", [])]):
                raise ValueError(f"unit {name!r} has an invalid static linkage source")
        target = int(field["target"])
        addend = int(field.get("addend", 0))
        if not 0 <= target <= 0xFFFFFFFF or not -0x80000000 <= addend <= 0x7FFFFFFF:
            raise ValueError(f"unit {name!r} has an invalid linkage target/addend")
    spans = unit.get("data_spans", [])
    if not isinstance(spans, list):
        raise ValueError(f"unit {name!r} data_spans must be a list")
    first_span = size
    for span in spans:
        offset, width = int(span["offset"]), int(span["width"])
        extent = set(range(offset, offset + width))
        if width <= 0 or offset < 0 or offset + width > size or occupied & extent:
            raise ValueError(f"unit {name!r} has an invalid data span")
        occupied.update(extent)
        covered_data.update(extent)
        first_span = min(first_span, offset)
    if not covered_data.issuperset(range(first_span, size)):
        raise ValueError(f"unit {name!r} data spans and DIR32 fields leave an uncovered tail")


def build_group(unit: dict[str, object]) -> tuple[object, ...]:
    return (
        str(unit["source"]),
        tuple(unit["profile"]),
        str(unit["entry_symbol"]),
        tuple(str(value) for value in unit.get("support_sources", [])),
        tuple(str(value) for value in unit.get("normal_support_sources", [])),
    )


def load(manifest: dict[str, object] | None = None) -> dict[str, object]:
    """Validate the manifest (the file by default) and return it."""
    with TARGET.open("rb") as stream:
        target = tomllib.load(stream)
    if manifest is None:
        with MANIFEST.open("rb") as stream:
            manifest = tomllib.load(stream)
    if manifest.get("schema_version") != 1:
        raise ValueError("match-units.toml must use schema_version = 1")
    if str(manifest.get("target_sha256", "")).lower() != str(target["target"]["sha256"]).lower():
        raise ValueError("match-unit target hash differs from config/target.toml")
    units = manifest.get("units", {})
    if not isinstance(units, dict):
        raise ValueError("match-units.toml [units] must be a table")
    text_start = int(target["pe"]["text_start"], 0)
    text_end = int(target["pe"]["text_end"], 0)
    groups: dict[Path, tuple[object, ...]] = {}
    extents: list[tuple[int, int, str]] = []
    symbol_targets: dict[str, tuple[int, str]] = {}
    for name, unit in units.items():
        if not isinstance(unit, dict):
            raise ValueError(f"unit {name!r} must be a table")
        missing = [key for key in ("artifact_kind", "source", "profile", "entry_symbol", "output_dir",
                                   "link_profile", "harness", "functions", "symbol",
                                   "target_address", "size", "linkages") if key not in unit]
        if missing:
            raise ValueError(f"unit {name!r} lacks {', '.join(missing)}")
        if unit["artifact_kind"] != "linked-pe":
            raise ValueError(f"unit {name!r}: only artifact_kind = \"linked-pe\" is supported")
        profile = unit["profile"]
        if (not isinstance(profile, list) or not all(isinstance(flag, str) and flag for flag in profile)
                or [flag.lower() for flag in profile].count("/gl") != 1):
            raise ValueError(f"unit {name!r} profile must be a switch list with one /GL")
        if unit["link_profile"] != LINK_PROFILE:
            raise ValueError(f"unit {name!r} link_profile differs from the driver")
        if unit["harness"] != HARNESS_KIND:
            raise ValueError(f"unit {name!r} harness differs from the driver")
        repository_source(unit["source"], f"unit {name!r} source")
        supports = unit.get("support_sources", [])
        normals = unit.get("normal_support_sources", [])
        if not isinstance(supports, list) or not isinstance(normals, list):
            raise ValueError(f"unit {name!r} support source lists must be arrays")
        for value in supports:
            repository_source(value, f"unit {name!r} support source")
        if (len(set(supports)) != len(supports) or unit["source"] in supports
                or not set(normals).issubset(supports)):
            raise ValueError(f"unit {name!r} has an ambiguous source graph")
        expected_object(unit)
        static_owner_selector(unit)
        address, size = int(unit["target_address"]), int(unit["size"])
        if size <= 0 or address < text_start or address + size - 1 > text_end:
            raise ValueError(f"unit {name!r} extent leaves target .text")
        validate_fields(name, unit, size)
        output = build_path(unit["output_dir"], f"unit {name!r} output_dir")
        group = build_group(unit)
        if groups.setdefault(output, group) != group:
            raise ValueError(f"units sharing {output.relative_to(ROOT)} must share one build graph")
        if not unit.get("candidate"):
            extents.append((address, address + size, name))
            for field in unit["linkages"]:
                if field.get("local"):
                    continue
                # ``target`` is the symbol address; ``addend`` is the field's
                # displacement from it, so one symbol has one target everywhere.
                value = int(field["target"])
                key = str(field["symbol"])
                previous = symbol_targets.setdefault(key, (value, name))
                if previous[0] != value:
                    raise ValueError(
                        f"symbol {key!r} binds {previous[0]:#x} in {previous[1]!r} "
                        f"but {value:#x} in {name!r}")
    extents.sort()
    for previous, current in zip(extents, extents[1:]):
        if current[0] < previous[1]:
            raise ValueError(f"units {previous[2]!r} and {current[2]!r} overlap in target .text")
    return manifest
