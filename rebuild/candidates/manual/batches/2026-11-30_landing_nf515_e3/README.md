# NF515 E3 (2026-11-30): the F514-1 letters and 0x0056FAD7. This dir: 0x0056FAD7. `_e3b/`: 0x00906380, 0x00908A20, 0x00908B50.

The checks are in `2026-11-30_landing_nf515_e1/README.md`.

- **0x0056FAD7:** `virtual OpenInventory`, so its self becomes `?OpenInventory@CTCInventoryExperience@@UAEXXZ`. It reaches agree_pdb,
  and research HOLDS line 27 closes.
- **0x00906380, 0x00908A20 and 0x00908B50 (e3b):** their local models take the protected letters.
  - Slot 64 becomes MBE, and `CCombatActionBase::InitialiseActionMovement` becomes MAE (R515-3).
  - 0x00908A20 also takes MAE on `CCombatActionBase::OnAnimationLoaded`.
  - objgate ALL_EQ on all three.
  - nf384 closes. nf295 line 356 was pulled and restored.
- **Line 3762** (UAE OnAnimationLoaded -> 0x00859EF0) is rewitnessed to the held 0x008C74F0. Its vftable slot 68 still binds that
  spelling, and retail vftable 0x0128154C slot 68 = 0x00859EF0.
- **Held: 0x008C74F0** (`pending/.../batches/E3_hold`). Its object keeps a leaf-referenced NEQ GetTrollBattle copy (R502-2), and it is
  also the Option S owner of 0x008C7D30. It goes to NF516.
