# C32X run z2: 0x004BFFC0 respelt to ClearHighlighted (unit RESPELL:004bffc0), with its three namespace-less callers

Four landed rows, re-authored in place, plus a comment-only header change. Paths are unchanged, so 0x004BFFC0's file keeps the name
`CTCGraphicAppearance_ClearMeshEffect_004bffc0.cpp` (as in z1).

**Three of the four rows stay strict HEADER_POLICY, the same as HEAD** (the callers; see Gates). The lander grades in-place rows non-strict,
and the runs a868 (0x00A86B30), b1 (0x00411250) and h12r landed callers the same way.

| row | was | now |
|---|---|---|
| 0x004BFFC0 | `_Forward` (free `extern "C"` stand-in over `ForwardTarget_004bfe20`; catalog `_global::TailJmp_ClearMeshEffect_004bffc0`) | `?ClearHighlighted@CTCGraphicAppearance@NGraphicAppearance@@QAEXPAX@Z` (Ego_r + FableWin) |
| 0x00646709 | calls 0x004BFFC0 as `?ClearMeshEffect@CTCGraphicAppearance@@QAEXPAX@Z` | calls the PDB name above; leaf and body unchanged |
| 0x0079EAA0 | same | same |
| 0x007CC120 | same, and calls 0x004BFAE0 as `?RemoveTintColour@CTCGraphicAppearance@@QAEXPAX@Z` | both calls take the namespace (`NGraphicAppearance::`, the PDB class) |

## Why
- Retail 0x004BFFC0 is five bytes, `jmp 0x004BFE20`. 0x004BFE20 is the landed `NGraphicAppearance::CTCGraphicAppearance::ClearMeshEffect`
  (bound, witness 0x004BFF60). The PDB name of 0x004BFFC0 is ClearHighlighted, and the table already binds it there (witness 0x007CE390).
- The table also bound the wrong spelling `?ClearMeshEffect@CTCGraphicAppearance@@QAEXPAX@Z` (no namespace) to 0x004BFFC0. Only the three
  callers above emitted it (object census below).
- **The row form:** the shared header already defines ClearHighlighted inline under FABLE_RETAIL_CTCGRAPHICAPPEARANCE_ORIGINAL_CURSOR_HELPERS.
  The landed 0x0064BFBA compiles that variant, so its object carries a pick-any copy of ClearHighlighted.
  - A first build defined the member out of line (the CARD_HIGHLIGHT_UPDATE_PASS32 declaration). It graded RELOCATION_MATCH, but the copy was a
    strict COMDAT: deflink showed a duplicate with 0x0064BFBA's copy (same bytes).
  - So the row includes the inline variant and makes the object emit it with a TU-internal address helper (`Fidelity: scaffolding`, the w1
    GetCardDef form). Both copies are now selection 2, 5 bytes, identical (evidence/LINK_z2.txt).
- **The callers:** each kept its local model, now inside `namespace NGraphicAppearance`, with the member respelt. No body change; same
  grades as HEAD.

## Gates
| | plain (head / new) | strict (head / new) | test |
|---|---|---|---|
| 0x004BFFC0 | RELOCATION_MATCH / RELOCATION_MATCH | RELOCATION_MATCH / RELOCATION_MATCH | PASS: new linked test, 15 cases (HEAD was a print-only placeholder) |
| 0x00646709 | RELOCATION_MATCH / RELOCATION_MATCH | HEADER_POLICY / HEADER_POLICY | PASS (landed test, unchanged) |
| 0x0079EAA0 | RELOCATION_MATCH / RELOCATION_MATCH | HEADER_POLICY / HEADER_POLICY | PASS (landed test, unchanged) |
| 0x007CC120 | RELOCATION_MATCH / RELOCATION_MATCH | HEADER_POLICY / HEADER_POLICY | PASS (landed test, unchanged) |

- The three callers' strict HEADER_POLICY is pre-existing: local models of CThing, CBaseObject, CTCSoundPlayer, CTCPhysicalShieldSpell,
  CTCMultiArrow and CDrawHighlightingTargetingCursor where engine headers exist. Not in this unit's scope.
- **The 0x004BFFC0 test** links the row object. It models ClearMeshEffect (the real body is the landed 0x004BFE20), calls ClearHighlighted on 3
  objects with 5 owner keys, and checks one forwarded call with the same this and owner each time. The pass pattern stays `PASS_004bffc0`.
  The test uses the out-of-line declaration (CARD_HIGHLIGHT_UPDATE_PASS32), so only the row's copy can satisfy the call. A comment in the
  test says why its defines must not be aligned with the row's.
- **pk:** 0x004BFFC0: 1 NOADDR, the TU-internal helper. Callers: 0x00646709 2 NOADDR; 0x0079EAA0 1 EQ / 5 NOADDR; 0x007CC120 1 EQ / 3 NOADDR.
  No NEQ.
- Purity genuine, source and test. No banned text.
- **Gates on the callers:** rungates reads lvw_new_st, which has no caller objects (HEADER_POLICY), so GATES.tsv has no pairs data for
  them. evidence/GATES_ns.tsv runs gates.py on lvw_new_ns, and evidence/GATES_head_ns.tsv does the same on HEAD's objects.
  - The callers' lines are the same in both: new_table 0, no split pairs.
  - definers: the pre-existing pick-any LowerBound copy (at 0x0040F020).
  - strong_extra: the full leaf of the two rows whose payload leaf is a short name.
  - 0x004BFFC0 improves: HEAD needed a new table line (`_ForwardTarget_004bfe20`). Now new_table is 0, and own_split is only the
    namespace-less ClearMeshEffect line, which TABLE_CHANGES deletes.
- **objcheck9 (lvw_new_ns, with TABLE_CHANGES):** 2 bad, against 3 at HEAD. The two left are the callers' short payload leaves (`Clear`,
  `RemoveEffectOnWeapon`), the same at HEAD.
- **llvm-nm:** the new caller objects reference only the namespaced spellings. No object references `?ClearMeshEffect@CTCGraphicAppearance@@`
  or `?RemoveTintColour@CTCGraphicAppearance@@` any more.
- **evidence/LINK_z2.txt:** four new objects + 0x0064BFBA's object (HEAD source compiled with vc71rtm). The ClearHighlighted copies are
  identical. One duplicate is left: a CVectorMap LowerBound, strict in 0x0064BFBA and pick-any in the two callers. The same check on the HEAD
  objects shows it; it is pre-existing.

## Landing files
- **SELF_SYMBOLS.tsv / relabel.tsv:** 0x004BFFC0 only (inplace.py).
- **CATALOG_CHANGES.tsv:** 0x004BFFC0 auto_re_name `_global::TailJmp_ClearMeshEffect_004bffc0` -> `NGraphicAppearance::CTCGraphicAppearance::ClearHighlighted`.
- **TABLE_CHANGES.tsv:** two deletes, both witnessed in this run.
  - `?ClearMeshEffect@CTCGraphicAppearance@@QAEXPAX@Z 004bffc0 00646709`.
  - `?RemoveTintColour@CTCGraphicAppearance@@QAEXPAX@Z 004bfae0 007cc120`. The namespaced line (witness 0x007CE390) stays.
  - **The census for both deletes is at object level (evidence/CENSUS_nm.txt).** Every landed rebuild/src/compiled source that names
    RemoveTintColour or ClearMeshEffect, other than this run's four rows, was compiled with fx/cc.sh vc71rtm (21 objects) and read with
    llvm-nm. None references either namespace-less spelling: 0 lines, including 0x007E33B0, 0x007E3420 and 0x0078CD80. So reloc_audit's
    RELOC_NAME line on 0x007E33B0 predates its current source. 0x0064BFBA's object (LINK_z2) names only ClearHighlighted.
- **HEADERS/engine/NGraphicAppearance_CTCGraphicAppearance.h:** comments only. ClearMeshEffect is 0x004BFE20, not 0x004BFFC0, and a note
  that row 0x004BFFC0 emits the inline body. No declaration changed.
  - **Merge evidence/HEADER.diff; do not copy the file over HEAD.** The copy is from a851b52337, and a whole-file copy would revert any
    later change.
  - Dropping the diff changes no object.
- DESCRIPTIVE_CHANGES / DEBT: header only.

## Tracker
- **EXPECTED_MOVES:** 0x004BFFC0 split_fixable -> agree_pdb.
- **evidence/TRACKER_SIM.tsv:** a base a851b52337 sim with the four sources, the header, the catalog change and TABLE_CHANGES applied. It
  shows only that move. 0x004BFAE0 stays split_fixable (see below).

## Base
- orig/ matches a851b52337. Not re-checked against 4842be8f06. None of my landed runs touch these four paths.
- T3_PORT_QUEUE: no line.

## Follow-ups seen
- **RESPELL:004bfae0:** the landed 0x004BFAE0 row is the stand-in `?Kill@@YIXPAUCParticleSystem@@HH@Z` (CParticleSystem_Kill_004bfae0.cpp).
  The PDB name is `?RemoveTintColour@CTCGraphicAppearance@NGraphicAppearance@@QAEXPAX@Z`, bound by witness 0x007CE390.
- **The 0x0064BFBA LowerBound copy:** a strict COMDAT beside pick-any copies, pre-existing (above).

## Landing order
One run. Independent of z1.
