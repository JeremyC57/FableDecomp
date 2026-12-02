# wfr3 landing (2026-12-02): closure pool C03, 6 binder rows, 9 naming moves

Landed together with pool C02 (`batches/2026-12-01_landing_wfr3_c02/`); hand-backs in `pending/2026-12-01_wfr3_handback/C02_C03/`.

- Rows: 0x00718A00 and 0x00B23170 (explicit instantiations of engine/CCountedPointer.h; the stored deleters 0x007180B0 / 0x00B230E0
  get their PDB names), 0x008C2490 (calls the CCreatureAction_JackGetUp ctor), 0x0096C9A0 (self respelled to
  ?Eat@CAIStateGroup_EatAtTable@@IAE_NPAVCThing@@@Z, calls the CCreatureAction_StopEatingAtTable ctor), 0x00B91F50
  (engine/CEngineCamera.h), 0x00B936E0 (engine/CEngineInternalPrimitiveBase.h).
- Moves: 9 split_fixable -> agree_pdb (0x007180B0 0x00718A00 0x00B230E0 0x00B23170 0x008C3810 0x0096C820 0x0096C9A0 0x00B308E0
  0x00B8FE60); 0 new splits. After C02 + C03: agree_pdb 32,879, agree_std 5,355.
- Rulings: C03-1 yes (a `_quarantine/` header does not serve a class, so a rename inside the row-local declaration is R522-7);
  C03-2 yes (the row's own stand-in class renamed to its PDB class rides with the callee rename; the renamed inline helpers are
  NOADDR pick-any copies, debt).
- Gates: as C02. Not applied (other_spelling): two derived slot adds for ??_7CCreatureAction_PickUpFoodAtTable@@6B@ (slot 0 uses the
  row-local stand-in `v00`), queued with the class's header work.
- Pulled by the porter before verification: 0x007222F0 (its strong Reset<CMeshMorphSet> specialization duplicates landed
  pick-any copies) and 0x00B47980 (header_lane: CEngineLightingManager.h lacks the FrameEnd override).
