# HP19 dsu dtor (2026-11-30): CDrawStatUpdates' destructor 0x00441B90 and scalar deleting destructor 0x00442CC0

The shared checks are in `2026-11-30_landing_hp19_transferin_686240/README.md`.

- **The change:** both rows are on CDrawBase's retail branch (`_IMPLICIT_DTOR` + `_HANDLES`) plus engine/NPlayerGui_CDrawStatUpdates.h.
  - Every CDrawStatUpdates copy is EQ. Strict goes HEADER_POLICY -> RELOCATION_MATCH on both rows.
- **0x00442CC0's self:** the stand-in becomes `??_GCDrawStatUpdates@NPlayerGui@@QAEPAXI@Z`, a FableWin-only name kept under the
  owner's one-PDB ruling (RHP19-2), with no descriptive line.
  - Its identity is read from the object: the leaf calls `??1CDrawStatUpdates` (REL32), whose table line is 0x00441B90.
  - Catalog relabel: `_global::ScalarDeletingDtor_00442cc0` -> ``NPlayerGui::CDrawStatUpdates::`scalar deleting destructor'``, the form
    of the other `??_G` rows. The name sits at no other address.
- **RHP19-1:** the `??_G` name is defined only by 0x0043B570 and 0x00441B90, both pick-any and EQ. So the pair lands without
  0x0043B570.
  - **Correction (HP20 landing):** 0x0043B570 also carries a pick-any NEQ `??1CDrawStatUpdates` copy (5 B, not leaf-referenced; HP19
    DEBT). Read only the `??_G` name, RHP19-1 as first worded would hold the pair on it. That copy goes EQ only on the branch that waits
    for these drawers, so the hold would be a cycle. RHP19-1 is narrowed in the brief: the hold applies to a name a unit newly lands or
    newly makes pick-any.
- **Held: 0x0043B570.** On the retail CDrawBase branch, 11 sibling DeleteData copies flip to NEQ (RHP19-3). HP20 ports those drawers.
- **Side effect:** 0x00443080 moves standin -> agree_unverified, because it shared the made-up self that 0x00442CC0 left (HOLDS line).
