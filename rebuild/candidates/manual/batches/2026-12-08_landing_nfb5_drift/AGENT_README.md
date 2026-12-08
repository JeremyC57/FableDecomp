# drift (NFB5, acctB_b12b7) -- 0x007720D0 is Drift(float, float, float), __fastcall

**Serves B's 0x00775350 CTCShop::UpdateStock** (open; not touched): after this run B's draft can declare the helper
`float FABLE_FASTCALL Drift(float, float, float)` with external linkage (B's notes: extern / inline / static grade the same) and its three
out-of-line calls bind 0x007720D0 by its self, no table line. B's draft today keeps a TU-local `static` copy (its R3 question): a non-static
definition in B's TU would be a second strong `?Drift@@YIMMMM@Z` beside this row (LNK2005), so B should declare it, or keep it inline / static.
Settling that linkage stays B's.

| address | old | new |
|---|---|---|
| 007720d0 (self) | made-up `?MoveTowards@@YGMMMM@Z` (__stdcall; Leaf `?MoveTowards@`) | `?Drift@@YIMMMM@Z` (__fastcall) |
| catalog / manifest | `_global::MoveTowards` | `_global::Drift` (relabel.tsv) |

## Name evidence (two PDB sets)
- FableWin.pdb 0x0261C950 `?Drift@@YIMMMM@Z` (called 5x from `?UpdateStock@CTCShop@@QAEXXZ` 0x0261C9D0, B's note) and Ego_r.pdb 0x0077F0D0
  `?Drift@@YIMMMM@Z` (egor_pdb_names.tsv). Proven: no descriptive line (the HEAD row comment called its name descriptive).
- Calling convention: YI = __fastcall; with three float arguments nothing goes in ecx / edx, so the callee pops 12 bytes (`ret 0Ch`): the
  same bytes as the old __stdcall spelling (grades below).
- Retail callers (evidence/CALLERS.txt): 0x007754C4 / 0x00775508 / 0x00775546, all inside B's 0x00775350 (FableWin: 5 calls; retail expands 2).
  No landed binder: the compile census (evidence/CENSUS_drift.txt; 227 sources naming MoveTowards / Drift / CTCShop, 0 CLFAIL) finds no
  object referencing either spelling, and only this row defining the old one.

## Port
- Same body, spelled `float FABLE_FASTCALL Drift(...)` (rebuild_abi.h). No header, no opt-in, no flags line (catalog default, as HEAD).
- Test: the HEAD test only exercised its own static copy; the new one calls the row (`float __fastcall Drift(float, float, float);`), same
  five cases, prints `007720d0_TEST PASS` (pass pattern unchanged).
- Source path keeps its HEAD name `rebuild/src/compiled/00/77/global_MoveTowards_007720d0.cpp` (a rename to `global_Drift_007720d0.cpp` is the
  coordinator's call).

## Gates (evidence/)
- GRADE_head_*: RELOCATION_MATCH PASS non-strict; strict LEAF_MISMATCH(?MoveTowards@@YGMMMM@Z) (bare `?MoveTowards@` leaf).
- GRADE_new_*: **RELOCATION_MATCH PASS strict and non-strict**; one WARN STANDIN_LEAF naming the old catalog label `_global::MoveTowards`
  (the payload carries HEAD's catalog). With relabel.tsv applied, `standin_leaf.standin('?Drift@@YIMMMM@Z', '_global::Drift')` = None, so it
  clears at landing (the sandbox grade GRADE_after_* still shows it because the payload's name field is HEAD's).
- RELSYM 0 problems. pk (pk_new / PK_MAIN, worktree and main tables): 2 NOADDR pick-any (`_fabsf`, `?fabs@@YAMM@Z`), as HEAD; no NEQ.
- PPCHECK 2 same; VTGATE2 / vtmi OK; PURITY genuine / genuine.
- TRACKER_drift.txt: exactly 1 move, 0x007720D0 agree_unverified -> agree_pdb (EXPECTED_MOVES.tsv).
- land_check pre stops at the claim (coordinator's); lcrest **PASS**.

## Tables
- TABLE_CHANGES.tsv: none. **reloc_bindings lines deleted or respelt: none** (no line names either spelling).
- SELF_SYMBOLS.tsv: 007720d0. relabel.tsv: 007720d0 -> _global / Drift.
