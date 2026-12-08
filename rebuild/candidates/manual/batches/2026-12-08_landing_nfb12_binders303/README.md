# Landing nfb12_binders303 (2026-12-08): D-NFB11-2, the 0x00512210 / 0x00512260 binders

Agent NFB12, coordinator account A. Agent README: AGENT_README.md.

- **0x006C0FD0 CTCBuyableHouse::Evict:** now binds `?SetHomeBuilding@` / `?SetWorkBuilding@CThingAICreature@@QAEXPAVCThingBuilding@@@Z`. It used to bind
  the stand-ins SetHome / SetWorkplace(CThing*). The row-local model declares the PDB methods.
- **0x00892E30 CGameScriptInterface::SetThingHomeBuilding:** now binds `?SetHomeBuilding@...` through engine/CThingAICreature.h, using existing
  opt-ins only. It used to bind `?AssignHomeBuilding@CThing_Retail@@...`.
- **reloc_bindings:** 3 deletes (the stand-in pairs). There are no adds: the PDB pairs are already bound (witness 0x00730070).
- **T3:** nf303's lines for 0x00512210 / 0x00512260 are pulled (T3_PULL.tsv). This completes R-NFB11-2.
- **Gates:**
  - pre PASS; lander 2 / 0.
  - Tracker: exactly the 2 expected moves, 0x00512210 / 0x00512260 split_fixable -> agree_pdb.
  - pk_all OK; re-witness 4 / 4; post PASS.
  - Strict is the same as at HEAD: Evict HEADER_POLICY, 0x00892E30 PASS.
- **Left open (not small):**
  - F-NFB11-4, 0x00C36340: two names.
  - F-NFB11-5, 0x00AD3720: binders.
  - Both need a class or element-type identification first.
