# 東方虹龍洞 ～ Unconnected Marketeers.

Agent workflow: follow [AGENTS.md](AGENTS.md). Use affected exact checks and
searchable Markdown knowledge; ordinary notes need no full CI or replay.

<p align="center">
  <img
    src="resources/title-screen.png"
    width="640"
    alt="Original Japanese TH18 1.00a title screen">
</p>

<p align="center">
  <img src="resources/progress.svg" alt="TH18 reconstruction progress">
</p>

This project reconstructs the original Japanese TH18 version 1.00a executable.
It tracks target identity, candidate boundaries, origin, source presence,
codegen exactness, native-product closure, runtime semantics and portability as
separate facts.

## Exact target

Supply your own legal copy at the ignored path `resources/th18.exe`.

| Property | Required value |
| --- | --- |
| Version | original Japanese 1.00a (not the Steam release) |
| Size | `847,360` bytes |
| SHA-256 | `5aeb74b19939a29a8cf06e4fe7777aaf9139e93478507e039f43318171020e9f` |
| MD5 | `9969cac756098c1da05a81de45437a70` |
| Image base | `0x00400000` |
| Entry point | `0x0048E5C9` |
| Linker | 14.28 (VS 2019 16.8.4) |

The pinned [thcrap version database](https://github.com/thpatch/thcrap-tsa/blob/25acfe37f0bed5008eb8b94afc3d72679fd50384/base_tsa/versions.js)
classifies this SHA-256 as `th18`, `v1.00a`, `(original)`. Steam, unpacked
Steam and Steamless executables have different digests.

Original executables, game data, Ghidra projects, decompiler output and
downloaded tools are private and never committed.

## Toolchain

Every game object in the target is LTCG C++ compiled by cl 19.28.29336 and
linked by link 14.28.29336 (VS 2019 16.8.4). `scripts/bootstrap-tools.py`
reinstalls that exact toolset with msvc-wine from the pinned VS 16.8.4
installer manifest, plus Windows SDK 10.0.19041 and D3DX9 (June 2010). Ghidra,
the JDK and Wine come from the shared Factory runtime
([SHARED_TOOLS.md](docs/SHARED_TOOLS.md)).

```bash
python3 scripts/bootstrap-tools.py
scripts/repo-python scripts/verify-target.py
scripts/repo-python scripts/verify-toolchain.py --check --execute
scripts/repo-python scripts/ci.py
```

## Exact comparison

A canonical unit in [match-units.toml](config/match-units.toml) cold-compiles
its source with `/GL`, links it with `/LTCG` into a non-runnable harness and
compares the PDB-owned extent of one function with the target, after checking
and rewriting every link-resolved field. See [ORACLES.md](docs/ORACLES.md).

```bash
scripts/repo-python scripts/probe-linked.py src/FileStream.cpp --name probe \
  --entry '?CloseFileStream@th18@@YAHXZ' --symbol '?CloseFileStream@th18@@YAHXZ' \
  --target 0x00402500 --disasm
scripts/repo-python scripts/replay-exact-units.py --unit file-stream-close
```

## Status

[PROGRESS.md](docs/PROGRESS.md) is generated from the ledgers and is the count
authority. A new agent reads [AGENTS.md](AGENTS.md), then
[the handoff](docs/RE_HANDOFF.md), then the selected owner's source and ledger
rows. [KNOWLEDGE_BASE.md](docs/KNOWLEDGE_BASE.md) holds durable TH18 findings.

## Required phase order

1. Reconcile authored boundaries and recover exact historical-toolchain units.
2. Close and exercise the faithful Windows i386 product, including data owners,
   initializers, resources, libraries and runtime scenarios.
3. Perform semantic reconstruction using both the original target and the
   reconstructed native product as runtime Oracles.
4. Start portability only after the native semantic baseline is trustworthy.

## Project map

- [`AGENTS.md`](AGENTS.md): session, evidence and commit rules.
- [`config/target.toml`](config/target.toml): target and observed PE/Rich facts.
- [`config/tools.lock.toml`](config/tools.lock.toml): compiler, linker, SDK,
  D3DX, Ghidra, JDK and Capstone locks.
- [`config/match-units.toml`](config/match-units.toml): canonical exact units.
- `config/functions.csv`, `function-origins.csv`, `function-boundaries.csv`,
  `matches.csv`: ledgers.
- [`docs/RE_WORKFLOW.md`](docs/RE_WORKFLOW.md): reconstruction loop.
- [`docs/ORACLES.md`](docs/ORACLES.md): claim-specific falsification rules.
- [`docs/TOOLS.md`](docs/TOOLS.md): command routing and toolchain notes.
- [`docs/RE_HANDOFF.md`](docs/RE_HANDOFF.md): current state and next work.
- [`docs/RE_ARTIFACTS.md`](docs/RE_ARTIFACTS.md): private inputs and retained artifacts.
- [`docs/KNOWLEDGE_BASE.md`](docs/KNOWLEDGE_BASE.md): TH18-only knowledge.

## License

This project uses the [MIT license](LICENSE).
