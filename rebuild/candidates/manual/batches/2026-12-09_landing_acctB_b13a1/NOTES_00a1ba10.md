# 0x00A1BA10 CNavigatorAStar::GetRandomNavigablePos(pos, distance, direction, spread) const -- MATCHED (B13A run 1, 2026-12-09): RELOCATION_MATCH, strict vland PASS (8 grades this row in ATTEMPTS.log)
## Lessons that applied
1. Earlier runs (hand292, Q7, egod e05/e06, codex pass24: 27 grades in other logs) ground the x87 operand order of the three height fadds
   by expression spelling only; none read FableWin's statement form or the landed same-TU sibling 0x00A1B5A0's header set.
2. FableWin debug copy 0x031AD860 (fwdis.py + fablewin_pdb_names.tsv through the ILT thunks) gives the statements and callees.
3. The landed sibling overload 0x00A1B5A0 (same TU) contains the same `x.Z = FindPosZAt(x + ADDITIONAL_HEIGHT_TO_CHECK_Z_FROM, true)` and
   retail orders its fadds the same way (0x00A1B665): copy its define / include block and global spelling.
## What made it match (symptom -> source form)
- Symptom: ours `fld global.X ; fadd ahead.X` (and Y), retail `fld ahead.X ; fadd global.X` (0x00A1BB07). The FableWin statement form alone
  (v1, v4: member operator+, `ahead.Z = ...; return ahead;`, sibling's anonymous non-const global) kept the residue on the OLD draft's
  header set; v6 = the sibling 0x00A1B5A0's define / include block (+ ADD2D / C2DVECTOR_ROTATE / C2DVECTOR_NORMALISE) with FableWin's
  spellings (GetMyNodeAt, IsNavigable, C2DVector(ahead), CNavigatorBase::FindPosZAt) -> RELOCATION_MATCH. Not isolated which define /
  include moves the operand order (not needed: the set is the same-TU landed row's).
- `else { }` round the straight/left/right search is byte-required (c2: without it DIFFER 33 hunks): `// Inferred:` scope note.
- FableWin's distance spelling `(x - pos).GetSquaredMagnitude2D()` grows the frame (c1: DIFFER(640v642)); the C2DVector difference
  spelling is kept (noted in the source).
- Hand-back: 00a1ba10.cpp (token-identical to v/v6.cpp), 00a1ba10_test.cpp (model test, vt PASS), payload.json + oracle.tsv, strict vland
  RELOCATION_MATCH PASS, no WARN / RELOC_; pick-any: no COMDAT bound to another address (both checkers empty). No header overlay.
- Doubts: the `else` block is Inferred (scope); the define set includes opt-ins this row does not use (the sibling's TU set, kept because
  include / define order can move c2 ordinals; the sibling is the same TU).
