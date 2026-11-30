# HP20 stc dtor (2026-11-30): 0x00442190 ??1CDrawSpiritTargetingCursor and 0x00443080 ??_GCDrawSpiritTargetingCursor

The checks are in `2026-11-30_landing_hp20_stamina_dtor/README.md`.

- **The change:** both rows are on engine/NPlayerGui_CDrawSpiritTargetingCursor.h plus the retail CDrawBase branch.
- **0x00443080's self:** `??_GCDrawSpiritTargetingCursor@NPlayerGui@@QAEPAXI@Z` (FableWin, one PDB).
  - Its leaf calls `??1CDrawSpiritTargetingCursor`, whose table line is 0x00442190 (witness 0x00443080).
  - This identifies the row HP19 moved as a side effect, and its HOLDS line closes.
- **Catalog:** relabelled to ``NPlayerGui::CDrawSpiritTargetingCursor::`scalar deleting destructor'``.
- **0x00442190** stays split_fixable. The STC DeleteData row 0x00443B00 (`@OnDie@4` self) binds the stand-in
  `?Cleanup_00442190@T@@QAEXXZ` (NF515), so its one-source descriptive line stays.
