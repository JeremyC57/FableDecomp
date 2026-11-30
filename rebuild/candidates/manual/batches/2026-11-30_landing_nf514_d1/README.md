# NF514 D1 (2026-11-30): 0x004437C0's self to DeleteData<CDrawStatUpdates> (a narrowing, ruling R514-1)

The checks shared with C1 are in `2026-11-30_landing_nf514_c1/README.md`.

- **The change:** `@OnDie@4` -> `?DeleteData@?$CCountedPointer@VCDrawStatUpdates@NPlayerGui@@@@SIXPAX@Z` (Ego_r and FableWin). It is
  in the landed 0x00443640 explicit-instantiation form, on HP19's NPlayerGui_CDrawStatUpdates.h.
- **Catalog:** relabelled to Module `CCountedPointer<NPlayerGui::CDrawStatUpdates>`, name DeleteData (functions.tsv,
  auto-re-candidates.tsv).
- **Tracker:** split_unknown -> split_fixable. The address stays split because 0x00444590's Reset row binds the stand-in
  `?Destroy_004437c0@@YIXPAX@Z` (F514-4, NF515). The research HOLDS line is narrowed.
- **R514-1 (coordinator via the advisor):** moving to an already-landed explicit-instantiation form replaces ALL_EQ and the `??_G` definer
  set with R503-1's gates plus RHP19-1. The conditions: every gained copy is pick-any and EQ or NOADDR, and the own row of each gained
  `??1` / `??_G` copy is landed. Checked here:
  - pk_all `--leaf` on the new object: 22 copies, all pick-any, 0 NEQ.
    - `??1CDrawStatUpdates` is EQ at 0x00441B90 (leaf-referenced), and `??_GCDrawStatUpdates` is EQ at 0x00442CC0. Both rows are landed.
    - The two `~vector` copies are EQ; the rest are NOADDR.
  - objgate's only added `??_` symbol is that pick-any `??_GCDrawStatUpdates` COMDAT, so the definer FAIL is exactly that copy.
  - Gained names are PDB (FableWin) or std. name_gate NO_WORSE.
  - Definer link 0 -> 0, and the plant adds +1 as stated. TABLE_CHANGES and HAND_TABLE_CHANGES are empty.
