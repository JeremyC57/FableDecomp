# runs/tp (DEF21): 0x0052EEC0 CComponent::GetTargetRelativeRenderPosition ported onto engine/NUISystem_CComponent.h (QBE -> UBE, slot 122)

ONE ROW. Old: a row-local `_quarantine/CComponent.h` model (`#define CComponent CComponent_PDB`, local C2DVector, padded struct, vftable
calls through a member-pointer union, self `?GetTargetRelativeRenderPosition@CComponent@NUISystem@@QBE?AVC2DVector@@XZ`). New: the shared
header's virtuals (slots 102 / 117 / 122 / 123), CUIScreenUnitConverter::ConvertVector out of line (existing opt-in
FABLE_RETAIL_CUISCREENUNITCONVERTER_VECTOR, binder to 0x0052E580 unchanged and still witnessed by this row) and C2DVector::operator+=
(existing opt-in FABLE_RETAIL_C2DVECTOR, as the landed CComponent-header rows 0x00547050 / 0x0054CBF0). Self = Ego_r + FableWin
`?GetTargetRelativeRenderPosition@CComponent@NUISystem@@UBE?AVC2DVector@@XZ`; every reference to 0x0052EEC0 is slot 122 of one of the 43
CComponent-derived vftables.
Body note: retail calls IsPositionIndependent twice (0x0052EF27, 0x0052EF39); the second test is kept as a nested `if` (the shape of an
inlined helper's guard; no helper name is invented). cmpfull: 0 differing lines (displacements included) on the third try (a named copy, then a const reference, of the parent
position kept a second stack slot; `position += ...` with operator+= shares the one temporary slot as retail does).
Evidence: strict RELOCATION_MATCH PASS, pk 0 NEQ (HEAD 0), relsym 0, no vtable emitted. No header changed (two existing opt-ins defined).
Test: new host model printing HEAD's registered `0052eec0_TEST PASS` (HEAD's test duplicated the row-local model's made-up helpers).
TABLE_CHANGES: none. EXPECTED_MOVES: 0x0052EEC0 agree_unverified -> agree_pdb. land_check pre: only the claim line; rest PASS, stale 0.
Clears the slot-122 CONFLICT of the hand-read ??_7CComponent (runs/cc). Independent of the other runs.
