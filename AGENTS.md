# TH18 reconstruction agent rules

## Highest priority: lightweight exact reconstruction and useful knowledge

These are the operator's workflow requirements. They override any instruction
that would mandate broad CI, repeated preflights, document/source-pin
refreshes, per-checkpoint audits or extra workflow machinery. Preserve the
actual exactness, target identity, natural-source and state-isolation rules.

- Prioritize exact reconstruction and reusable knowledge. Use the shortest
  useful loop: inspect relevant state, analyze/edit, compile and compare the
  affected scope, retain useful learning, and create a coherent checkpoint.
- Use existing repository scripts and composable Bash. Add only the smallest
  change needed for an observed problem. Do not introduce a framework, schema,
  registry, state machine, generalized validator, test family or reporting
  process merely to make a local reconstruction task look more engineered.
- Documentation, knowledge and handoff edits require no compiler, analyzer,
  full CI, cold replay or receipt refresh. Inspect the diff. Check syntax only
  for machine-readable inputs actually changed.
- Source changes need the complete affected exact comparison, including its
  owned extents and relocations. Recheck known consumers of changed shared
  inputs. Tool changes need relevant positive/negative cases and a bounded
  real smoke. Run a broad suite only for an explicit request or a demonstrated
  impact that cannot be narrowed; state that reason first.
- Do not add tests or live freshness gates for prose hashes, prompt wording,
  progress totals, handoff tables or ordinary source spelling. Bind exact
  evidence to executable inputs and relevant verification settings. Keep Git
  metadata as provenance. Never edit historical results to manufacture a pass.
- Plain Markdown is sufficient for knowledge: record the finding, applicable
  target/compiler/scope, useful failed attempts and open questions. Search
  relevant sections; do not read an entire large knowledge journal.
- Write documentation and knowledge in natural, fluent English (Japanese only
  where a game string or name requires it). Lead with the concrete finding and
  connect the evidence and next action clearly. State a real uncertainty once
  when it changes a decision; do not add defensive boilerplate.
- Keep the handoff focused on current work, reproducible commands, blockers and
  the next useful action. Generate progress from the canonical ledgers.
- Preserve dirty/untracked work, the target, current comparison inputs, this
  game's Wine prefix and the Ghidra project. Exactness still requires a
  complete strict comparison; knowledge and successful commands alone confer
  no exact credit.

## Commits

Use English local commits whose subject starts with `claude-opus-5.5: `, for
example `claude-opus-5.5: match the file stream close owner`. Use the
repository's configured Git identity. Add no trailers (no `Co-authored-by`,
`Signed-off-by` or generated-by lines). Never push. Commit substantive progress
during the work rather than one large batch at the end.

## Target and recovery

Only the original Japanese TH18 v1.00a executable is valid: 847,360 bytes,
SHA-256 `5aeb74b19939a29a8cf06e4fe7777aaf9139e93478507e039f43318171020e9f`.
The canonical private input is `resources/th18.exe`. Keep it read-only, ignored
and uncommitted. Steam, unpacked-Steam and Steamless executables are different
targets. Do not search `/mnt` or set `TH18_TARGET_PATH` without an explicit
operator request.

At session entry, inspect `git status --short --branch` and the diff, recover
dirty work, then read `docs/RE_HANDOFF.md` and the relevant source and ledger
rows. Consult workflow and Oracle details for the lane being used rather than
rereading every document.

Use `scripts/repo-python` for repository Python. Before target-dependent work,
run `scripts/repo-python scripts/verify-target.py`. Check the toolchain with
`scripts/repo-python scripts/verify-toolchain.py --check`; run `--execute` on
setup, toolchain changes or a compiler/Wine problem, not before every unit.

## Exact work and acceptance

- Work on one bounded owner or a coherent infrastructure batch and leave a
  reviewable local checkpoint. Compare the first complete natural source early.
- Keep compiler/linker jobs serial at nice 10 with bounded runtime and logs
  (the toolchain frontends do this). Every TH18 game object is LTCG C++ built
  by cl 19.28.29336; keep `/GL` and the linked-PE lane. Do not transplant
  another game's compiler or flags.
- Preserve strict complete-owner bytes, every link-resolved field, fixed local
  destinations, required callee bindings and the actual ABI. Only a complete,
  target-bound, cold-reproducible zero-difference comparison may enter
  `config/matches.csv`. Near matches stay candidates (`candidate = true`).
- Use natural source. Never copy target bytes, manufacture returns, add inert
  padding, force registers through fake ABI declarations, or patch target code.
- Replay new and affected exact owners with explicit `--unit` selectors. Do not
  replay the whole cohort merely because units share a header.
- Do not add host simulations of allocation failure, null paths, exceptions,
  lifecycles, sanitizers or mutation campaigns for ordinary exact work. A small
  probe is appropriate only to resolve a specific current mismatch.
- Comparator self-tests are needed when the comparator changes, limited to the
  affected mechanism (`scripts/test-linked-oracle.py`).

## Evidence and later phases

Keep boundary review, origin, source presence, exact codegen, product closure,
runtime validation and portability independent. Ghidra names, types and
boundaries are provisional. Record durable TH18 facts in
`docs/KNOWLEDGE_BASE.md` and the handoff.

Adjacent reconstructions (TH10, TH16, TH20 and others) may suggest hypotheses,
never TH18 bytes, layouts, ownership or exactness. Consult them only for a
concrete lead. Unknown TH18 facts stay unknown.

Product build/runtime closure, semantic dual-Oracle work and portability are
later phases. Do not require their tests to finish an exact unit, and do not
claim them from exactness.

## Storage

Keep scratch and logs below `.analysis/`, builds below `build/`, tools below
`.tools/`, the Ghidra database below `ghidra-project/`. Delete superseded trial
outputs once their useful findings are recorded; a short note in
`docs/RE_ARTIFACTS.md` describing the retained scope is enough. Never commit
original game binaries or data, databases, toolchains, generated decompiler
text, credentials or private endpoints.

## Shared Factory runtime

Ghidra, the JDK and the Wine executable come from the shared Factory store
([docs/SHARED_TOOLS.md](docs/SHARED_TOOLS.md)); repository scripts work without
the Factory MCP. Keep this game's prefix (`.tools/wineprefix-msvc1428`, win64),
analyzer project, Java state, target and compiler isolated. Do not install
duplicate tools or inherit another game's `WINEPREFIX`.
