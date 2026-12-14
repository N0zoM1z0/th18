"""Cold MSVC 14.28 LTCG diagnostic-link harness shared by probes and replay.

The harness compiles one primary source (plus explicit support sources) with
``/GL``, links them with ``/LTCG`` into a non-runnable PE32 image, and binds every
unresolved external to a unique data anchor. The linker map and PDB then give
the complete contribution of each function, which the comparator checks against
the target. Results never establish production ownership or link context.
"""

from __future__ import annotations

from pathlib import Path
import re
import struct

from toolchain import ToolchainError, compile_source, run_tool, windows_path


ROOT = Path(__file__).resolve().parents[1]
LINK_PROFILE = [
    "/LTCG",
    "/NODEFAULTLIB",
    "/SUBSYSTEM:CONSOLE",
    "/MACHINE:X86",
    "/INCREMENTAL:NO",
    "/FIXED:NO",
    "/DYNAMICBASE:NO",
    "/BASE:0x00400000",
    "/DEBUG:FULL",
    "/OPT:NOREF",
    "/OPT:NOICF",
    "/SAFESEH:NO",
]
ANCHOR_PREFIX = "_th18_ltcg_probe_anchor_"
# The target's DLL import libraries. LTCG generates `call [__imp_X]` for a
# function it can see is imported even when the header lacks dllimport
# (D3DX9), so imports must resolve through real import libraries, not anchors.
IMPORT_LIBRARIES = [
    "kernel32.lib", "user32.lib", "gdi32.lib", "ole32.lib", "oleaut32.lib",
    "d3d9.lib", "d3dx9.lib", "dsound.lib", "dinput8.lib", "winmm.lib", "xinput.lib",
]
HARNESS_KIND = "import-libraries-64k-anchors-v1"
UNRESOLVED_MARKER = "unresolved external symbol "
LTCG_OBJECT_PREFIX = bytes.fromhex("0000ffff")
MAX_ATTEMPTS = 8
# Each anchor reserves this much .bss so a member or element field such as
# `table+0x14E` stays inside its own symbol and its addend is unambiguous.
ANCHOR_SIZE = 0x10000


def remove_files(paths: list[Path]) -> list[str]:
    removed = []
    for path in paths:
        if not path.exists():
            continue
        if not path.is_file():
            raise ToolchainError(f"cold-build output is not a file: {path}")
        path.unlink()
        removed.append(str(path.relative_to(ROOT)))
    return removed


def is_ltcg_object(path: Path) -> bool:
    """An LTCG object is an anonymous object header for i386, not normal COFF."""
    data = path.read_bytes()[:8]
    return len(data) == 8 and data[:4] == LTCG_OBJECT_PREFIX and data[6:8] == b"\x4c\x01"


def unresolved_symbols(output: str) -> list[str]:
    result = []
    for line in output.splitlines():
        if UNRESOLVED_MARKER not in line:
            continue
        tail = line.split(UNRESOLVED_MARKER, 1)[1]
        decorated = re.search(r"\((\S+)\)(?:\s+referenced.*)?$", tail)
        symbol = decorated.group(1) if decorated else tail.split()[0]
        if symbol not in result:
            result.append(symbol)
    return sorted(result)


def write_anchors(directory: Path, symbols: list[str]) -> tuple[Path, Path, dict[str, str]]:
    source = directory / "link-anchors.c"
    output = directory / "link-anchors.obj"
    aliases = directory / "link-aliases.rsp"
    bindings = {symbol: f"{ANCHOR_PREFIX}{index:04d}" for index, symbol in enumerate(symbols)}
    source.write_text(
        "/* Diagnostic-only, non-runnable unresolved-symbol address anchors. */\n"
        + "".join(f"unsigned char {anchor[1:]}[{ANCHOR_SIZE:#x}];\n" for anchor in bindings.values()),
        encoding="ascii",
    )
    aliases.write_text(
        "".join(f"/ALTERNATENAME:{symbol}={anchor}\n" for symbol, anchor in bindings.items()),
        encoding="ascii",
    )
    compile_source(source, output, ["/TC", "/O2", "/GS-", "/DNDEBUG"])
    return output, aliases, bindings


def validate_link_entry(image_path: Path, map_path: Path, pdb_path: Path, entry: str,
                        source_objects: list[Path]) -> dict[str, object]:
    from linked_image import PEImage, linked_functions, map_publics

    image = PEImage(image_path)
    pe_offset = struct.unpack_from("<I", image.data, 0x3C)[0]
    entry_rva = struct.unpack_from("<I", image.data, pe_offset + 24 + 16)[0]
    address = image.image_base + entry_rva
    allowed = {path.name.lower() for path in source_objects}
    publics = [item for item in map_publics(map_path) if item["symbol"] in {entry, "_" + entry}]
    if len(publics) != 1:
        raise ToolchainError("requested LTCG entry has no unique linker-map identity: " + entry)
    public = publics[0]
    owner = str(public["object"]).replace("\\", "/").rsplit("/", 1)[-1].lower()
    if public["address"] != address or "f" not in public["flags"] or owner not in allowed:
        raise ToolchainError("PE entry does not identify requested maintained code: " + entry)
    functions = [item for item in linked_functions(image_path, map_path, pdb_path)["functions"]
                 if item["symbol"] == public["symbol"] and int(str(item["address"]), 0) == address]
    if len(functions) != 1 or int(functions[0]["size"]) <= 0:
        raise ToolchainError("requested LTCG entry has no unique complete PDB contribution")
    return {"requested": entry, "symbol": public["symbol"], "address": f"0x{address:08X}",
            "object": owner, "size": int(functions[0]["size"])}


def cold_link(source: Path, directory: Path, entry: str, profile: list[str],
              support_sources: list[Path] | None = None,
              normal_support_sources: list[Path] | None = None) -> dict[str, object]:
    """Compile and link one LTCG graph from scratch below ``directory``."""
    if not any(flag.lower() == "/gl" for flag in profile):
        raise ToolchainError("LTCG source profile must contain /GL")
    directory = directory.resolve()
    try:
        directory.relative_to((ROOT / "build").resolve())
    except ValueError as exc:
        raise ToolchainError("LTCG link directory must stay below build/") from exc
    directory.mkdir(parents=True, exist_ok=True)
    supports = [path.resolve() for path in (support_sources or [])]
    normals = {path.resolve() for path in (normal_support_sources or [])}
    if len(set(supports)) != len(supports) or source.resolve() in supports:
        raise ToolchainError("LTCG support sources must be unique and differ from the primary")
    if not normals.issubset(supports):
        raise ToolchainError("normal support sources must also be support sources")

    primary_object = directory / "source.ltcg.obj"
    support_objects = [
        directory / f"support-{index:02d}-{path.stem}.{'normal' if path in normals else 'ltcg'}.obj"
        for index, path in enumerate(supports)
    ]
    image = directory / "source.exe"
    map_path = directory / "source.map"
    pdb = directory / "source.pdb"
    anchor_files = [directory / name for name in (
        "link-anchors.c", "link-anchors.obj", "link-anchors.pdb", "link-anchors.log", "link-aliases.rsp")]
    removed = remove_files([
        image, map_path, pdb, primary_object, *support_objects, *anchor_files,
        *sorted(directory.glob("link-attempt-*.log")), *sorted(directory.glob("*.ltcg.log")),
    ])

    compile_source(source, primary_object, list(profile))
    if not is_ltcg_object(primary_object):
        raise ToolchainError("primary source did not produce an LTCG object")
    normal_profile = [flag for flag in profile if flag.lower() != "/gl"]
    for path, output in zip(supports, support_objects):
        compile_source(path, output, normal_profile if path in normals else list(profile))

    objects = [primary_object, *support_objects]
    symbols: list[str] = []
    bindings: dict[str, str] = {}
    logs = []
    for attempt in range(1, MAX_ATTEMPTS + 1):
        remove_files([image, map_path, pdb])
        extra: list[str] = []
        if symbols:
            anchor_object, aliases, bindings = write_anchors(directory, symbols)
            extra = [windows_path(anchor_object), "@" + windows_path(aliases)]
        arguments = [
            "/NOLOGO", *LINK_PROFILE, f"/ENTRY:{entry}",
            f"/MAP:{windows_path(map_path)}", f"/PDB:{windows_path(pdb)}",
            f"/OUT:{windows_path(image)}",
            *(windows_path(path) for path in objects), *extra, *IMPORT_LIBRARIES,
        ]
        log = directory / f"link-attempt-{attempt}.log"
        linked = run_tool("link.exe", arguments, log=log)
        logs.append(log)
        if linked.returncode == 0:
            break
        observed = unresolved_symbols(linked.stdout)
        if {entry, "_" + entry} & set(observed):
            raise ToolchainError("requested LTCG entry is unresolved; refusing a data anchor: " + entry)
        if not observed:
            raise ToolchainError(f"LTCG link failed without unresolved symbols:\n{linked.stdout.strip()}")
        new = sorted(set(observed) - set(symbols))
        if not new:
            raise ToolchainError("anchored LTCG link repeated unresolved symbols: " + ", ".join(observed))
        symbols = sorted(set(symbols) | set(new))
    else:
        raise ToolchainError(f"anchored LTCG link exceeded {MAX_ATTEMPTS} attempts")
    if not all(path.is_file() for path in (image, map_path, pdb)):
        raise ToolchainError("LTCG link did not produce image, map and PDB")
    return {
        "entry_identity": validate_link_entry(image, map_path, pdb, entry, objects),
        "object": primary_object,
        "objects": objects,
        "image": image,
        "map": map_path,
        "pdb": pdb,
        "cold_removed": removed,
        "unresolved_symbols": symbols,
        "anchor_bindings": bindings,
        "link_logs": logs,
    }
