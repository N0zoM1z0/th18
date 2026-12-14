#!/usr/bin/env python3
"""Reproduce the locked TH18 compiler, SDK, D3DX and Python environment.

Installs into ignored ``.tools/`` and ``.venv/``: the pinned msvc-wine
checkout, the VS 2019 16.8.4 installer manifest (hash-checked), the MSVC
14.28.29336 x86 toolset for both x86 and x64 hosts with Windows SDK 10.0.19041,
and the D3DX9 June 2010 NuGet package. Ghidra, the JDK and Wine come from the
Factory shared runtime (docs/SHARED_TOOLS.md). Run with system python3.
"""

from __future__ import annotations

import hashlib
from pathlib import Path
import shutil
import subprocess
import sys
import tomllib
import urllib.request
import zipfile


ROOT = Path(__file__).resolve().parents[1]
TOOLS = ROOT / ".tools"
DOWNLOADS = TOOLS / "downloads"


def sha256(path: Path) -> str:
    digest = hashlib.sha256()
    with path.open("rb") as stream:
        for block in iter(lambda: stream.read(1024 * 1024), b""):
            digest.update(block)
    return digest.hexdigest()


def download(url: str, output: Path, expected: str) -> Path:
    output.parent.mkdir(parents=True, exist_ok=True)
    if not output.exists():
        partial = output.with_suffix(output.suffix + ".part")
        urllib.request.urlretrieve(url, partial)
        if sha256(partial) != expected:
            raise ValueError(f"download checksum mismatch: {url}")
        partial.replace(output)
    if sha256(output) != expected:
        raise ValueError(f"cached download checksum mismatch: {output}")
    return output


def main() -> int:
    for command in ("git", "wine", "msiextract", "cabextract", "uv"):
        if shutil.which(command) is None:
            raise SystemExit(f"missing prerequisite: {command}")
    with (ROOT / "config" / "tools.lock.toml").open("rb") as stream:
        lock = tomllib.load(stream)
    TOOLS.mkdir(exist_ok=True)

    repository = TOOLS / "msvc-wine"
    item = lock["msvc_wine"]
    if not repository.is_dir():
        subprocess.run(["git", "clone", item["repository"], str(repository)], check=True)
    head = subprocess.check_output(["git", "-C", str(repository), "rev-parse", "HEAD"], text=True).strip()
    if head != item["commit"]:
        subprocess.run(["git", "-C", str(repository), "checkout", "--detach", item["commit"]], check=True)

    item = lock["vs_manifest"]
    manifest = download(item["url"], ROOT / item["file"], item["sha256"])
    msvc = lock["msvc"]
    for host in ("x86", "x64"):
        folder = "Hostx86" if host == "x86" else "Hostx64"
        cl = ROOT / msvc["selection"] / "VC/Tools/MSVC" / msvc["directory_version"] / "bin" / folder / "x86/link.exe"
        if cl.is_file():
            continue
        subprocess.run([
            sys.executable, "-I", str(repository / "vsdownload.py"), "--manifest", str(manifest),
            "--accept-license", "--sdk-version", "10.0.19041", "--architecture", "x86",
            "--host-arch", host, "--with-workload", "no", "--with-asan", "no", "--with-atl", "no",
            "--with-dia", "no", "--with-msbuild", "no", "--with-devcmd", "no", "--skip-recommended",
            *(["--with-sdk", "no"] if host == "x64" else []),
            "--dest", str(ROOT / msvc["selection"]), "--cache", str(DOWNLOADS / "msvc"),
        ], check=True, cwd=TOOLS)

    item = lock["dxsdk_d3dx"]
    destination = ROOT / item["selection"]
    if not (destination / "build/native/include/d3dx9.h").is_file():
        archive = download(item["url"], DOWNLOADS / Path(item["url"]).name, item["sha256"])
        with zipfile.ZipFile(archive) as stream:
            stream.extractall(destination)

    python = lock["python"]
    venv = ROOT / python["environment"]
    if not (venv / "bin" / "python").exists():
        subprocess.run(["uv", "venv", "--python", "python3", str(venv)], check=True)
    subprocess.run(["uv", "pip", "install", "--python", str(venv / "bin" / "python"),
                    "-r", str(ROOT / python["requirements"])], check=True)
    subprocess.run([str(ROOT / "scripts" / "repo-python"), str(ROOT / "scripts" / "verify-toolchain.py"),
                    "--check"], check=True)
    print("TH18 tools installed. Attach the Factory shared runtime, then run "
          "scripts/repo-python scripts/verify-toolchain.py --execute")
    return 0


if __name__ == "__main__":
    try:
        raise SystemExit(main())
    except (OSError, KeyError, ValueError, subprocess.CalledProcessError) as error:
        print(f"error: {error}", file=sys.stderr)
        raise SystemExit(1)
