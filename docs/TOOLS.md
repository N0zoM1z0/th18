# Tool routing

| Need | Command | Authority |
| --- | --- | --- |
| Verify the private target | `scripts/repo-python scripts/verify-target.py` | Size, hashes, PE structure and Rich record stream |
| Verify shared analyzer surfaces | `scripts/repo-python scripts/verify-analysis-tools.py` | Ghidra/JDK file identity and JDK banner |
| Check the pinned toolchain | `scripts/repo-python scripts/verify-toolchain.py --check` | Hashes of every locked compiler, linker, library and SDK file |
| Execute the toolchain smoke | `scripts/repo-python scripts/verify-toolchain.py --check --execute` | cl/link banners, normal and `/GL` compiles, LTCG harness link with PE/map/PDB binding; on setup, toolchain change or a Wine problem |
| Disassemble target code | `scripts/repo-python scripts/disasm-target.py ADDRESS [SIZE] [--bytes]` | Raw target bytes; size defaults to the ledger extent |
| Probe a source against the target | `scripts/repo-python scripts/probe-linked.py SOURCE --name NAME --entry ENTRY --symbol SYMBOL --target ADDRESS [--support SRC] [--profile "..."] [--disasm]` | Cold LTCG link below `build/probe/NAME`, field-masked byte diff and a draft unit; no acceptance authority |
| Validate the unit graph | `scripts/repo-python scripts/build-match-unit.py --check` | Manifest shape, field extents, overlap and one-address-per-symbol checks |
| Build one canonical unit | `scripts/repo-python scripts/build-match-unit.py --unit NAME` | Cold `/GL` compile and `/LTCG` link; no exactness by itself |
| Compare one canonical unit | `scripts/repo-python scripts/compare-linked-function.py --unit NAME` | PE/map/PDB-bound complete extent, exhaustive field validation and target replay |
| Cold-replay exact units | `scripts/repo-python scripts/replay-exact-units.py --unit NAME [--unit NAME...] [--json]` | One cold build per shared graph, then strict comparison of each selected unit |
| Oracle negative controls | `scripts/repo-python scripts/test-linked-oracle.py [--unit NAME]` | Mutated fields, extents and bindings must be rejected; run when the comparator changes |
| Initialize the Ghidra project | `scripts/repo-python scripts/ghidra.py import` | Import, analyze, attest and export the provisional inventory (rewrites `config/functions.csv` and `config/function-origins.csv`; only for a fresh project) |
| Attest the Ghidra project | `scripts/repo-python scripts/ghidra.py check` | Target/project binding |
| Query Ghidra | `scripts/repo-python scripts/ghidra.py query .analysis/q/OUT.txt OPERATION ARG...` | Read-only provisional analysis; operations: `function`, `disassemble`, `callers`, `callees`, `xrefs_to LIMIT ADDR...`, `xrefs_from`, `list_functions`, `search_strings` |
| Decompile functions | `scripts/repo-python scripts/ghidra.py decompile .analysis/q/OUT.c ADDRESS...` | Source hypotheses only |
| Regenerate progress | `scripts/repo-python scripts/progress.py [--check]` | `docs/PROGRESS.md` and `resources/progress.svg` from the ledgers |
| Lightweight CI | `scripts/repo-python scripts/ci.py [--full]` | Syntax of changed machine inputs plus whitespace; `--full` adds the self-tests and the unit-graph check |
| Reinstall the toolchain | `python3 scripts/bootstrap-tools.py` | Reproduces `.tools/` and `.venv/` from the lock |

## Compiler and linker

The target's Rich header records the linker, cvtres and all 75 game objects as
build 29336, and every game object as LTCG C++ (product 0x109). VS 2019 16.8.4
ships exactly that toolset (`Microsoft.VisualCpp.Tools.HostX86.TargetX86`
14.28.29336); its cl and link banners report 19.28.29336 and 14.28.29336.0.
`config/tools.lock.toml` pins the VS 16.8.4 installer manifest, the msvc-wine
commit used to unpack it, the D3DX9 package and file hashes.

`scripts/toolchain.py` runs the x86-hosted `cl.exe` and the x64-hosted
`link.exe`. The x86-hosted linker writes PDBs through `mspdbsrv.exe` over NTLM
RPC; Wine cannot authenticate that without winbind and the link fails with
LNK1101. The x64-hosted linker writes the PDB in process and loads the
same-version x86 code generator, so the Wine prefix is win64. A 2-function
smoke produced identical `.text` from both linker hosts.

Tools receive absolute `Z:` paths and an explicit `INCLUDE`/`LIB` built from the
lock: MSVC headers, Windows SDK 10.0.19041 (`ucrt`, `shared`, `um`) and the D3DX9
headers. The SDK's own `d3d9.h`, `dinput.h`, `dsound.h` and `Xinput.h` cover the
other DirectX imports. Each compile writes a log next to its object.

## Linked-PE harness

`scripts/ltcg_link.py` compiles the primary source (and any support sources)
with `/GL`, links with the fixed `LINK_PROFILE`, an explicit entry and the
target's DLL import libraries (`IMPORT_LIBRARIES`), and turns every other
unresolved external into a unique 64 KiB `.bss` anchor through
`/ALTERNATENAME`. Real import libraries matter: LTCG calls a function it knows
is imported through its IAT slot even when the header lacks `dllimport`. The anchor size keeps member and element fields such as
`table+0x15E` inside their own symbol so each addend is unambiguous. The image
is deliberately non-runnable. `/FIXED:NO` keeps base relocations so every
absolute field is enumerable, and `/DEBUG:FULL` yields the PDB whose DBI section
contributions give exact function extents.

LTCG can give a function a private register ABI chosen from its callers (for
example `this` in ECX and a float in XMM1 at 0x00402A60). Making the function
itself the link entry keeps the standard ABI, which is right only when the
target's function also uses it. Otherwise link the real caller as the entry or
support source so the optimizer observes the same call graph.

## Ghidra

Ghidra 12.1.3 and Temurin JDK 21.0.12.1 come from the Factory shared store
through `.tools/ghidra` and `.tools/jdk`. The project is `ghidra-project/TH18`.
Every Ghidra command attests the target hash, image layout and sampled mapped
bytes before running a script. Put query output below `.analysis/`.
