# Landing DEF7 (2026-12-06): runs cuiicons and actz, batch b1, and the rulings on DEF7's questions

Order: `2026-12-06_landing_def7_cuiicons` (3 respells), then this b1, then `2026-12-06_landing_def7_actz` (1 respell + header opt-in).
The coordinator re-ran land_check pre on both runs at HEAD 77f31d56a1 (the agent's base was 64f2559611): PASS.

- **cuiicons:** 0x00431C20 `?GetSizeofClass@CUIIconsDef@NUISystem@@UAEKXZ`, 0x00431DD0 `??_GCUIIconsDef@NUISystem@@UAEPAXI@Z`, 0x00456948
  `??_GCHeroPostcardGeneratorDef@@UAEPAXI@Z`; relabel of the two `scalar deleting destructor'` catalog names; tracker exactly the 3 expected
  moves (agree_pdb 33,400). Gained copies all NOADDR (R524-1 notes), including the anonymous-namespace `delete new` emitter (gdtor
  precedent, no retail address). Slot reader: 6 of 7 derived lines applied (`SLOT_TABLE_CHANGES_applied.tsv`); the 7th would bind
  `??_ECParentDefClassBase@@UAEPAXI@Z` at 0x004303F0, landed as the stand-in `?CMemoryBlock_Destructor@CMemoryBlockOverlay@@QAEPAU1@E@Z`
  (a second name): not applied, queued `PRIORITY def10` to verify the owner.
- **b1:** 0x00432E00 NUISystem::CUIIconsDef::Alloc, RELOCATION_MATCH strict, objcheck9 0 problems (slot 20 now binds the respelt name).
- **actz:** 0x00842460 `??0CCreatureAction_ActivateZTarget@@QAE@AAVCThingCreatureBase@@@Z` onto the shared header's virtual model with
  `FABLE_RETAIL_CCREATUREACTION_ACTIVATEZTARGET_CTOR` (add-only; its 2 includers preprocess identically). Tracker: the one expected move
  (the other 3 reported moves are the cuiicons rows, same base; accepted by hand). Slot reader: 2 of 3 lines applied; `??_E` at 0x0084AAA0
  not applied (landed `??_G`, and `??_E` is its weak alias: one address, one name).

## Rulings on RULINGS_NEEDED.tsv
1. **0x0062E9B0, anonymous-namespace class.** Use the exe's RTTI hash (`?A0x13af75c9`, GOTCHAS 501). For ruling 9, a slot target passes when it
   equals a PDB-set / bound / landed name after the `?A0x` hash is normalised (the hash is a per-TU artefact). The Clone slot 0x0062F380 is a
   global-namespace stand-in in a non-zero slot, so respell it first (same run is fine); the `??_G` 0x0062EB00 is slot 0 and may stay NOADDR,
   but respell it in the same run where it is cheap.
2. **Ports with BEH-set binder rows (0x0069FFD0, 0x005CC091, 0x0085C190, 0x006290E0).** The def lane does each unit whole (ctor / dtor plus
   its binders and the table `replace`) as one run: a binder's edit is its call spelling, and the six headers are granted. R1 implicit-dtor
   opt-ins where both PDBs mark the dtor compiler-generated: accepted. 0x0085C190: real `C3DVector` members in the granted header's virtual
   model, as an add-only opt-in: accepted. Any other BEH header goes to HEADER_REQUESTS.tsv.
- 0x0062AE50 stays held after two honest attempts (register allocation, VERDICTS_b2_held.tsv); a third form is fair game later.
- 0x013B8B04: unproven (`CYesNo*` best evidence); stays queued.
- Landing flag: every grade, compile and land_check call waits while `$S/LANDING_IN_PROGRESS` exists, not only vland.
