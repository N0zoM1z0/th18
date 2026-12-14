# TH18 private inputs and retained artifacts

## Protected inputs

- `resources/th18.exe`: the read-only Japanese v1.00a target. The extracted
  game (data, BGM, configurator) is outside the repository at
  `../game_exe/`.
- `.tools/`: msvc-wine checkout, VS 16.8.4 manifest, MSVC 14.28.29336 (both
  hosts) with Windows SDK 10.0.19041 under `.tools/msvc`, D3DX9 under
  `.tools/dxsdk-d3dx`, Factory shared-runtime links and this game's win64 Wine
  prefix `.tools/wineprefix-msvc1428`. `.tools/downloads/` caches the package
  payloads (about 1 GB) so `bootstrap-tools.py` can reinstall offline; delete it
  if space matters.
- `.venv/`: the Python environment with the pinned Capstone and pefile.
- `ghidra-project/`: the analyzed TH18 project.

## Build outputs

`build/match/NAME/` holds each canonical unit's cold PE, map and PDB, which the
comparator reads; replay rebuilds them. `build/probe/` and
`build/toolchain-smoke/` are disposable.

## Scratch

`.analysis/q/` holds Ghidra query and decompile output and `.analysis/logs/`
holds tool logs. Both are disposable once findings are recorded.
