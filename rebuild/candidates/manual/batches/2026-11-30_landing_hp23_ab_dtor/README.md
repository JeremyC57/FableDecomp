# HP23 ab dtor (2026-11-30): 0x00441EE0 ??1CDrawAbilityButtons, 0x00442F00 ??_GCDrawAbilityButtons + the header's implicit-dtor opt-in

The checks are in `2026-11-30_landing_hp23_force_helpers/README.md`.

- **Header (a body change, includers proven):** `#ifndef FABLE_RETAIL_NPLAYERGUI_CDRAWABILITYBUTTONS_IMPLICIT_DTOR` around the user
  destructor, because retail 0x00441EE0 is implicit (no vptr store).
  - The size assert is pinned as `FABLE_STATIC_ASSERT_AT(35, ...)`, so its line-keyed name does not move.
  - equiv_check 0 of 4 differ. The coordinator's includer recompile is equal.
- **New selves:**
  - 0x00441EE0: `??1CDrawAbilityButtons@NPlayerGui@@QAE@XZ` (Ego_r and FableWin);
  - 0x00442F00: `??_GCDrawAbilityButtons@NPlayerGui@@QAEPAXI@Z` (FableWin, one PDB).
- **Checks:**
  - Byte-equal (297 / 30 B), pk 0 NEQ. The scratch 0x0043B570 gate flips exactly the three AB copies.
  - `??_7CEnginePrimitiveHandle` is the same one-slot table (RHP22-4).
- **Table:** one replace. The R495-2 lines found by the re-witness are in `R495_2_REWITNESS.tsv` here.
