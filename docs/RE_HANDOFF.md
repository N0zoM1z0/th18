# TH18 reconstruction handoff

Read [AGENTS.md](../AGENTS.md), then this brief and the relevant source.
[PROGRESS.md](PROGRESS.md) is generated from the ledgers;
[matches.csv](../config/matches.csv) is the exact-count authority.

## State

The repository is bootstrapped (2026-12-14): target identity, pinned MSVC
19.28.29336 / link 14.28.29336 under Wine, the linked-PE LTCG Oracle with
negative controls, an analyzed Ghidra project, provisional ledgers for 2271
Ghidra functions and the first exact owner.

| Unit | Function | Target | Size | Fields |
| --- | --- | --- | ---: | ---: |
| `file-stream-close` | `th18::CloseFileStream` | 0x00402500 | 46 | 6 DIR32 |

## Resume

```sh
git status --short --branch
scripts/repo-python scripts/verify-target.py
scripts/repo-python scripts/verify-toolchain.py --check
scripts/repo-python scripts/replay-exact-units.py --unit file-stream-close
```

Run `scripts/repo-python scripts/verify-toolchain.py --check --execute` after
any toolchain or Wine change.

## Next useful work

1. **LTCG private-ABI owners.** The rest of the file-stream API (0x00402220,
   0x004023E0, 0x004024A0) takes its argument in ECX. A direct caller as the
   link entry reproduces that ABI: `th18::FileExists` (0x00402220, source in
   `src/FileStream.cpp`) already matches all 128 bytes masked under a probe
   caller. Promote it by reconstructing one real caller (0x004731B0, 474
   bytes, is the smallest of 0x00452CB0/0x00462680/0x004731B0/0x00474400) and
   using it as the entry with `FileStream.cpp` as a support source. The replay
   loader 0x00462680 would also cover 0x004024A0 and 0x00402500's callers.
   This is the lane most TH18 owners need.
2. **Profile evidence.** Find an owner that distinguishes `/Oy-` (see the EBP
   frame at 0x00401150), `/fp:` mode and the C++ language mode, and record the
   result before matching many owners with an untested profile.
3. **Inventory.** Add the atexit thunks at 0x00401000-0x0040114F, then classify
   CRT/library origins (static CRT from about 0x0048D000 on; Ghidra's FID
   names identify some) so authored progress excludes them.
4. **Largest owners.** After 1-3, rank authored owners by size and pick the
   largest well-understood subsystem.

## Open questions

- Is the critical-section table at 0x00521660 standalone or part of a larger
  global object?
- Which production flags beyond the reproduction profile were used?
