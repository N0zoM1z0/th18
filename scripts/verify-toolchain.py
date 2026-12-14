#!/usr/bin/env python3
"""Verify the pinned MSVC 14.28 toolchain declaration and, optionally, execute it.

``--check`` hashes every locked compiler, linker, library and SDK file.
``--execute`` also runs the compiler and linker banners under this game's Wine
prefix, compiles a normal and a ``/GL`` object and links an LTCG diagnostic
image through the canonical harness. Neither grants TH18 exactness credit.
"""

from __future__ import annotations

import argparse
import hashlib
import json
from pathlib import Path
import sys
import tomllib

import toolchain
from ltcg_link import cold_link, is_ltcg_object


ROOT = Path(__file__).resolve().parents[1]
SMOKE = ROOT / "build" / "toolchain-smoke"
SMOKE_SOURCE = """\
struct Counter {
    int value;
    __declspec(noinline) int Step(int amount);
};

int Counter::Step(int amount)
{
    value += amount * 3;
    return value;
}

extern "C" int SmokeEntry()
{
    static Counter counter;
    return counter.Step(7);
}
"""


def sha256(path: Path) -> str:
    return hashlib.sha256(path.read_bytes()).hexdigest()


def check() -> dict[str, object]:
    with (ROOT / "config" / "tools.lock.toml").open("rb") as stream:
        lock = tomllib.load(stream)
    files = toolchain.verify_files(all_files=True)
    manifest = lock["vs_manifest"]
    path = ROOT / str(manifest["file"])
    if path.is_file() and sha256(path) != manifest["sha256"]:
        raise toolchain.ToolchainError("VS 16.8.4 manifest hash mismatch")
    return {"locked_files": len(files), "compiler": lock["msvc"]["compiler_version"]}


def banner(executable: str) -> str:
    completed = toolchain.run_tool(executable, [], timeout=300)
    return completed.stdout.strip().splitlines()[0] if completed.stdout.strip() else ""


def execute() -> dict[str, object]:
    data = toolchain.lock()
    observed = {"cl.exe": banner("cl.exe"), "link.exe": banner("link.exe")}
    if observed["cl.exe"] != data["compiler_banner"]:
        raise toolchain.ToolchainError(f"unexpected compiler banner: {observed['cl.exe']!r}")
    if observed["link.exe"] != data["linker_banner"]:
        raise toolchain.ToolchainError(f"unexpected linker banner: {observed['link.exe']!r}")
    SMOKE.mkdir(parents=True, exist_ok=True)
    source = SMOKE / "smoke.cpp"
    source.write_text(SMOKE_SOURCE, encoding="ascii")
    normal = SMOKE / "smoke.normal.obj"
    toolchain.compile_source(source, normal, ["/TP", "/O2", "/GS-"])
    if normal.read_bytes()[:2] != b"L\x01":
        raise toolchain.ToolchainError("normal compile did not produce i386 COFF")
    linked = cold_link(source, SMOKE / "ltcg", "SmokeEntry", ["/TP", "/O2", "/GS-", "/GL"])
    if not is_ltcg_object(Path(linked["object"])):
        raise toolchain.ToolchainError("/GL compile did not produce an LTCG object")
    from linked_image import linked_functions

    functions = linked_functions(linked["image"], linked["map"], linked["pdb"])["functions"]
    symbols = sorted(str(function["symbol"]) for function in functions)
    if "?Step@Counter@@QAEHH@Z" not in symbols:
        raise toolchain.ToolchainError(f"LTCG smoke lost its noinline member: {symbols}")
    return {"banners": observed, "ltcg_functions": symbols,
            "entry": linked["entry_identity"], "anchors": linked["unresolved_symbols"]}


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--check", action="store_true", help="hash the locked files")
    parser.add_argument("--execute", action="store_true", help="also run a compiler/linker smoke")
    args = parser.parse_args()
    if not args.check and not args.execute:
        parser.error("choose --check and/or --execute")
    try:
        report = check()
        if args.execute:
            report["execute"] = execute()
    except (OSError, KeyError, ValueError) as error:
        print(f"error: toolchain verification failed: {error}", file=sys.stderr)
        return 1
    print(json.dumps(report, indent=2))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
