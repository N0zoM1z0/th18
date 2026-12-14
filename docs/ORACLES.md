# Oracle policy

An Oracle is a replayable mechanism that can falsify a bounded claim. No single
view supplies every kind of truth.

| Claim | Minimum useful Oracle | Acceptance boundary |
| --- | --- | --- |
| Target identity | size, SHA-256/SHA-1/MD5, PE structure, Rich stream | exact agreement with `config/target.toml` |
| Ghidra routing | Ghidra attestation of hash, layout, entry and sampled mapped bytes | exact target agreement before analysis |
| Boundary/ownership | target control flow, references, tables, adjacent bytes | complete reviewed extent; unknown if ambiguous |
| Compiler generation | Rich records plus hash- and banner-pinned compiler/linker | observed toolset build, not per-unit flags |
| Source presence | maintained source and ledger mapping | no exactness credit |
| LTCG structural diagnosis | `probe-linked.py`: cold link, PDB extent, masked diff | routes work; no exactness credit |
| LTCG codegen exactness | canonical linked-PE unit, exhaustive field manifest, cold replay | zero difference over the full PDB-owned extent |
| Native product closure | cold compile/link graph, imports, resources, data owners | no missing production owner (later phase) |
| Runtime semantics | deterministic scenarios against original and native products | both Oracles agree on declared observables (later phase) |
| Port behavior | native baseline plus port scenario | separate claim (later phase) |

Ghidra is the semantic-analysis provider, not an exactness Oracle. Decompiler
text, names, types and candidate extents stay provisional. A successful build
or a plausible runtime cannot waive missing bytes, fields or owners.

## TH18 codegen lane

Every TH18 game object is LTCG C++, so game code has one exactness lane:
`artifact_kind = "linked-pe"`. A normal-COFF comparison of a `/GL` object is
meaningless because the object holds compiler IL, not machine code. Static CRT
and library bodies (Rich builds 29118 and 26715) are excluded from authored
progress; an archive-member lane can be added if they ever need byte proofs.

## Canonical linked-PE acceptance

`scripts/compare-linked-function.py` accepts one unit when all of these hold:

1. The PE CodeView GUID/age equals the PDB's, and the map's timestamp and
   preferred base equal the PE's. The compared function is the unique map
   public (or the declared static) whose start equals a PDB section
   contribution owned by the declared object (`source.ltcg.obj`, or the
   `pdb_source` support object). The contribution size must equal `size`.
2. The hash-pinned Capstone 5.0.6 decoder consumes the extent, or the
   undecoded tail is covered by PE base-relocation DIR32 fields and declared
   `data_spans` (jump tables).
3. The set of link-resolved fields is exactly the manifest's `linkages`: every
   PE base relocation inside the extent (DIR32) and every external direct
   control-transfer immediate (REL8/16/32). Branches inside the contribution
   are compared as raw bytes.
4. Each symbolic field resolves through the linker map (or its unique anchor
   alias) to exactly `candidate_target - addend`. A `local = true` DIR32 field
   must keep the same offset from the function start in candidate and target.
5. After each field is rewritten to its reviewed target value, every byte of
   the extent equals the target.

`scripts/match_units.py` also rejects overlapping target extents and any symbol
that binds two different target addresses across canonical units. That keeps a
draft binding honest: the probe reads target values from the target bytes, and
consistency across owners is what makes a name mean something.

Acceptance establishes reproducibility of that bounded function in the declared
LTCG context. It does not make the anchor image runnable or establish
production ownership, TU partition, link order, data ownership or product
closure. The compile profile in a unit is a reproduction profile, not a claim
about ZUN's original flags.

## Harness details that matter for exactness

- Unresolved externals become 64 KiB `.bss` anchors via `/ALTERNATENAME`, so
  `symbol+addend` fields stay inside their own anchor.
- The entry symbol is a real maintained function. LTCG may change a
  function's ABI or inline it according to its callers; choose the entry and
  support sources so the optimizer sees the target's call graph.
- `/OPT:NOREF` and `/OPT:NOICF` keep every compiled function and prevent
  identical-COMDAT folding from moving the compared body.

## Self-tests

`scripts/test-linked-oracle.py` mutates an exact unit's manifest in memory: a
shifted DIR32 target, a changed addend, a wrong symbol, a dropped field, a short
extent, a moved target address and a conflicting cross-unit binding must each
be rejected or mismatch. Run it when the comparator, loader or harness changes.
