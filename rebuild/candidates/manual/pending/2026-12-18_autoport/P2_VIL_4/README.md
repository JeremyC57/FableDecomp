# Kit P2_VIL_4: CTCVillage::GetBestCrateTaskForThing moves onto the shared header with its PDB callees, and the 0x0065B6DD catalog and comment fixes, 2 rows, 3 tracker moves

Producer P2 (PLAN6, lane C units), queue unit class:CTCVillage (symbol-map unit 004). Built at a78fbce8c9 with `respell_batch.py prep` /
`build --headers` (2 rows proven, 4 renames, 2 leafeq, 1 self respell, 4 table lines, 0 left).

- **0x00658EA0 GetBestCrateTaskForThing.** Was `?GetBestCrateTaskForThing@CTCVillage_Retail@@QAEPAUCVillageTaskCarryCrateCalls@@PAVCThing@@@Z`
  on a row-local CTCVillage_Retail (pads, a CrateTasks head pointer, a FindBestCrateTaskForThing stand-in). The 35 bytes call
  IsThereACratePutDownTask 0x00658E09 and, if it returns true, the landed private const template GetBestTaskForThing<CVillageTaskCarryCrate>
  0x0065F884 over CrateTasks +0x60. Ego_r.pdb / FableWin.pdb name it
  `?GetBestCrateTaskForThing@CTCVillage@@QAEPAVCVillageTaskCarryCrate@@ABVCThing@@@Z` (the landed caller 0x00943C20 binds it). The row now
  models `this` with engine/CTCVillage.h: CRATETASK, GETBESTTASKS (P2_VIL_3) and the new CRATEPUTDOWN_DECL, in the P2_VIL_3 0x00658E90
  form. Leaf EQ.
  Callees take their PDB spellings (HAND lines, from reloc_bindings): `?IsThereACratePutDownTask@CTCVillage@@QBE_NXZ` (Ego_r.pdb 0x0069ADDA /
  FableWin.pdb 0x0216B379, const; the home 0x00658E09 keeps its stand-in self, the port dropped in P2_VIL_1) and the template's Ego_r spelling
  for 0x0065F884.
- **Header `engine/CTCVillage.h`.** New add-only, declaration-only opt-in FABLE_RETAIL_CTCVILLAGE_CRATEPUTDOWN_DECL (the const
  IsThereACratePutDownTask). No layout change; no other opt-in declares it; no in-class inline copy exists.
- **0x0065B6DD (the P2_VIL_2 evidence correction).** The identity comment said the row is "the only Ego_r tc_village.obj member left
  without a retail home". That is wrong: IsGamingTime and SetStanceToHero have none either. The comment now says so. ORACLE_EDITS gives
  the row its catalog name CTCVillage::RemoveVillageMember, which was still the stale RemoveThingAndUpdateCameraPoints. The source change is
  comment only. respell_batch passes a row only with a respelt pair, so HAND.tsv carries an identity map line on one of its callees
  (`?erase@?$SList@V?$CIntelligentPointer@VCThing@@@@@@QAE...` -> itself, with no address target, so it is map-only and changes no table line). That line only lets the row reach the
  leaf proof (LEAFEQ.tsv: unchanged); the object is the same. respell_batch left that row's OWNERS.tsv leaf empty (a map-only line has no
  census target), so the leaf, its unchanged self `?RemoveVillageMember@CTCVillage@@QAEXABVCThing@@@Z`, was filled in by hand for gate step 5.

**Addresses taken.** 00658ea0, 0065b6dd (catalog / comment only) (lane C / P2).

**Moves (3).** 00658ea0 split_fixable -> agree_pdb; 0065f884 split_fixable -> agree_pdb (its stand-in binder FindBestCrateTaskForThing goes);
00658e09 split_unknown -> split_fixable. The last is measured by the build's tracker check (FINDINGS.tsv): the caller now binds its PDB
spelling while its self is still a stand-in. It is added to EXPECTED_MOVES by hand.

## Landing
- Queue subject: `land: P2_VIL_4, CTCVillage::GetBestCrateTaskForThing moves onto the shared header with its PDB callees, and 0x0065B6DD gets its catalog name and a corrected comment, 2 rows, 3 tracker moves (PLAN6 kit P2_VIL_4)`
- Body: `0x00658EA0 is the 35-byte CTCVillage::GetBestCrateTaskForThing. It now models this with engine/CTCVillage.h and calls the const IsThereACratePutDownTask and the landed GetBestTaskForThing<CVillageTaskCarryCrate> by their PDB spellings. 0x0065B6DD's catalog name becomes RemoveVillageMember, and its identity comment no longer calls it the only unhomed tc_village member. Built at a78fbce8c9: 2 moves to agree_pdb, 1 to split_fixable.`
