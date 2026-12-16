# TH18 private inputs and retained artifacts

## Protected inputs

- `resources/th18.exe`: the read-only Japanese v1.00a target. The extracted
  game (data, BGM, configurator) is outside the repository at
  `../game_exe/`.
- `.tools/`: msvc-wine checkout, VS 16.8.4 manifest, MSVC 14.28.29336 (both
  hosts) with Windows SDK 10.0.19041 under `.tools/msvc`, D3DX9 under
  `.tools/dxsdk-d3dx`, Factory shared-runtime links and this game's win64 Wine
  prefix `.tools/wineprefix-msvc1428`. `.tools/downloads/` is an optional
  bootstrap cache (about 1 GiB). Removing it leaves the installed toolchain
  intact; reinstalling may need to fetch the pinned packages again.
- `.venv/`: the Python environment with the pinned Capstone and pefile.
- `ghidra-project/`: the analyzed TH18 project.

## Build outputs

For direct comparison, keep `source.exe`, `source.map`, `source.pdb` and
`link-aliases.rsp` in `build/match/NAME/`. Scoped replay rebuilds all four from
source. Objects and logs in completed builds, `build/probe/` and
`build/toolchain-smoke/` are disposable once findings are recorded.

## Scratch

Old Ghidra exports and trial logs are disposable. Keep scratch probe source
or build recipes that are still useful; `.analysis/abi-probe/caller.cpp` is
referenced by the knowledge base. The Ghidra cache is rebuildable, but keep
local settings and the separate `ghidra-project/` database.

The old game-test prefix `.analysis/runtime-prefix` was removed after saving
its score files and configuration to `.analysis/runtime-saves/th18/`. If you
need to run the original game again, use a separate runtime prefix, not the
compiler prefix.
