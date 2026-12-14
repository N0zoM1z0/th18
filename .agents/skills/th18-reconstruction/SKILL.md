---
name: th18-reconstruction
description: Reconstruct complete TH18 v1.00a owners with local Ghidra and the pinned MSVC 19.28 LTCG byte Oracle; prioritize exactness.
---

# TH18 reconstruction

Follow `AGENTS.md`, the current `docs/RE_HANDOFF.md` and the relevant source
and ledger rows. Consult `docs/RE_WORKFLOW.md` and `docs/ORACLES.md` for the
linked-PE lane. Recover dirty work first.

Verify the target before target work. Probe a complete natural source early
with `scripts/probe-linked.py`, then promote a reviewed unit and cold-replay it
with `scripts/replay-exact-units.py --unit NAME`. Preserve full extents, every
field, fixed local destinations, the real ABI and cold reproducibility before
claiming exactness. Keep origin/source/product/runtime/port status separate.

Keep scratch in `.analysis/`, accepted TH18 facts in the repository and a
coherent local checkpoint with the `claude-opus-5.5: ` subject prefix and no
trailers. Never push.
