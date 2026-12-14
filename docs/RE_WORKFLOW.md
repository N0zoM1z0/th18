# Reconstruction workflow

[AGENTS.md](../AGENTS.md) is the operational authority if this summary is stale
or conflicts with current instructions.

## Bounded exact loop

1. Recover status/diff and read the handoff plus relevant source and ledger
   rows. Verify the target before target work.
2. Pick one owner and record it in the handoff. Stay on it through a complete
   cold match or record why it is parked.
3. Review the target: entry, exits, padding, tables, callers, callees, ABI and
   the globals it touches (`disasm-target.py`, `ghidra.py query/decompile`).
4. Write complete natural source under `src/` and probe it early:

   ```sh
   scripts/repo-python scripts/probe-linked.py src/X.cpp --name x-owner \
     --entry '?Owner@th18@@YAHXZ' --symbol '?Owner@th18@@YAHXZ' \
     --target 0x00402500 --disasm
   ```

   The probe prints a draft `[units.NAME]` with every field. Review each
   binding: a name must mean one target address everywhere.
5. Investigate one evidence-backed model at a time. A near match grants no
   partial credit. Do not manufacture ABI, returns, padding or target bytes.
6. Promote the reviewed draft into `config/match-units.toml`, then cold-replay
   it explicitly. Run it twice for a newly accepted owner:

   ```sh
   scripts/repo-python scripts/replay-exact-units.py --unit x-owner
   ```

7. Update `config/functions.csv`, `config/function-origins.csv`,
   `config/function-boundaries.csv` and `config/matches.csv`, record durable
   knowledge, regenerate progress, run `scripts/repo-python scripts/ci.py`,
   inspect the diff and commit.

## Validation budget

Ordinary exact work uses the native complete-byte Oracle. `scripts/ci.py`
checks changed Python, JSON, TOML, CSV and shell syntax plus whitespace; it
needs no target, Wine or compiler. A docs-only batch needs no rebuild, Ghidra
call or replay. Run `scripts/test-linked-oracle.py` when the comparator, loader
or harness changes.

## Later phases

After exact reconstruction: close the faithful Windows i386 product (data
owners, initializers, resources, libraries, runtime scenarios), then semantic
reconstruction against both the original and the native product, then
portability. Exact functions alone do not establish a runnable product.
