"""Pinned MSVC 14.28 (VS 2019 16.8.4) compiler and linker frontends under Wine.

All compiler and linker jobs run through the Factory shared Wine launcher with
this repository's own prefix, serially, at nice 10. Paths given to the tools are
absolute ``Z:`` paths so map/PDB object names stay attributable.
"""

from __future__ import annotations

import hashlib
import os
from pathlib import Path
import subprocess
import sys
import tomllib


ROOT = Path(__file__).resolve().parents[1]
TOOLS_LOCK = ROOT / "config" / "tools.lock.toml"
DEFAULT_TIMEOUT = 900


class ToolchainError(ValueError):
    """Raised when the pinned toolchain cannot be selected or run."""


def lock() -> dict[str, object]:
    with TOOLS_LOCK.open("rb") as stream:
        data = tomllib.load(stream)
    if "msvc" not in data:
        raise ToolchainError("config/tools.lock.toml has no [msvc] section")
    return data["msvc"]


def msvc_root() -> Path:
    configured = os.environ.get("TH18_MSVC_ROOT")
    return Path(configured or ROOT / str(lock()["selection"])).resolve()


LINKER_TOOLS = {"link.exe", "lib.exe", "cvtres.exe", "dumpbin.exe"}


def tool_dir(executable: str = "cl.exe") -> Path:
    """Compiler-front-end tools run x86-hosted; the linker runs x64-hosted.

    The x86-hosted linker writes PDBs through mspdbsrv over NTLM RPC, which
    this Wine setup cannot authenticate (LNK1101). The x64-hosted linker
    writes PDBs in process and loads the same-version x86 code generator.
    """
    data = lock()
    host = data["linker_host"] if executable.lower() in LINKER_TOOLS else data["compiler_host"]
    return msvc_root() / "VC" / "Tools" / "MSVC" / str(data["directory_version"]) / "bin" / str(host) / "x86"


def sha256(path: Path) -> str:
    digest = hashlib.sha256()
    with path.open("rb") as stream:
        for block in iter(lambda: stream.read(1024 * 1024), b""):
            digest.update(block)
    return digest.hexdigest()


def verify_files(*, all_files: bool = False) -> dict[str, str]:
    """Check the hash of the compiler and linker binaries (or every locked file)."""
    data = lock()
    files = dict(data["files"])
    selected = files if all_files else {
        key: value for key, value in files.items()
        if Path(key).name.lower() in {"cl.exe", "link.exe", "c1.dll", "c1xx.dll", "c2.dll"}
    }
    root = msvc_root()
    observed = {}
    for relative, expected in selected.items():
        path = root / relative
        if not path.is_file():
            raise ToolchainError(f"missing pinned toolchain file: {relative}")
        actual = sha256(path)
        if actual != expected:
            raise ToolchainError(f"toolchain file hash mismatch: {relative}")
        observed[relative] = actual
    return observed


def wine_command(*arguments: object) -> list[str]:
    return [sys.executable, str(ROOT / "scripts" / "shared_runtime.py"), "wine", "--",
            *(str(value) for value in arguments)]


def windows_path(path: Path) -> str:
    # The prefix maps Z: to the Unix root; avoid a Wine round trip per path.
    resolved = Path(os.path.abspath(path))
    return "Z:" + str(resolved).replace("/", "\\")


def environment() -> dict[str, str]:
    data = lock()
    root = msvc_root()
    msvc = root / "VC" / "Tools" / "MSVC" / str(data["directory_version"])
    kits = root / "Windows Kits" / "10"
    sdk = str(data["sdk_version"])
    include = [
        msvc / "include",
        kits / "Include" / sdk / "ucrt",
        kits / "Include" / sdk / "shared",
        kits / "Include" / sdk / "um",
        *(ROOT / value for value in data.get("extra_include", [])),
    ]
    libraries = [
        msvc / "lib" / "x86",
        kits / "Lib" / sdk / "ucrt" / "x86",
        kits / "Lib" / sdk / "um" / "x86",
        *(ROOT / value for value in data.get("extra_lib", [])),
    ]
    result = os.environ.copy()
    for name in ("INCLUDE", "LIB", "LIBPATH", "CL", "_CL_", "LINK", "_LINK_"):
        result.pop(name, None)
    result["INCLUDE"] = ";".join(windows_path(path) for path in include)
    result["LIB"] = ";".join(windows_path(path) for path in libraries)
    # Wine passes the Unix environment to Windows processes; keep the
    # compiler from inheriting a Unix temporary directory spelling.
    result.pop("TMP", None)
    result.pop("TEMP", None)
    return result


def run_tool(executable: str, arguments: list[str], *, timeout: int = DEFAULT_TIMEOUT,
             log: Path | None = None) -> subprocess.CompletedProcess[str]:
    tool = tool_dir(executable) / executable
    if not tool.is_file():
        raise ToolchainError(f"missing pinned tool {executable}; see docs/TOOLS.md")
    command = ["nice", "-n", "10", *wine_command(tool, *arguments)]
    completed = subprocess.run(
        command, cwd=ROOT, env=environment(), stdout=subprocess.PIPE,
        stderr=subprocess.STDOUT, text=True, errors="replace", timeout=timeout,
    )
    output = completed.stdout.replace("\r\n", "\n")
    completed.stdout = output
    if log is not None:
        log.parent.mkdir(parents=True, exist_ok=True)
        log.write_text(f"$ {executable} {' '.join(arguments)}\nexit={completed.returncode}\n{output}",
                       encoding="utf-8")
    return completed


def compile_source(source: Path, output: Path, profile: list[str], *,
                   log: Path | None = None) -> subprocess.CompletedProcess[str]:
    """Compile one source to one object with an explicit, complete profile."""
    if not profile:
        raise ToolchainError("compile profile must be explicit")
    if any(flag.lower().startswith(("/fo", "/fd")) for flag in profile):
        raise ToolchainError("compile profile may not redirect the object or PDB")
    output.parent.mkdir(parents=True, exist_ok=True)
    for stale in (output, output.with_suffix(".pdb")):
        if stale.exists():
            stale.unlink()
    arguments = [
        "/nologo", "/c", *profile,
        f"/Fo{windows_path(output)}", f"/Fd{windows_path(output.with_suffix('.pdb'))}",
        windows_path(source),
    ]
    completed = run_tool("cl.exe", arguments, log=log or output.with_suffix(".log"))
    if completed.returncode != 0 or not output.is_file():
        try:
            label = source.relative_to(ROOT)
        except ValueError:
            label = source
        raise ToolchainError(f"compile failed for {label}:\n{completed.stdout.strip()}")
    return completed
