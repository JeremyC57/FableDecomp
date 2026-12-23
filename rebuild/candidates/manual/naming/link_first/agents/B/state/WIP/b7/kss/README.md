# B_SCRIPT_SLOTS_1: nine deleting destructors of script classes and eight slot methods get their own names

Account B link-first kit (B7), from sheet SCRIPT_SLOTS. Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/B_SCRIPT_SLOTS_1.tsv`, `logs/HAND.tsv`, `logs/edits.patch`).
Built at __BASE__. Gated at __GATED__.

**Problem.** Seventeen functions that retail reaches only through a class table had stand-in names, most of them shared (`_Clear@8`, `?Run@T@@QAEXXZ`, `CThingSwitch_CompositeScalarDeletingDestructor`, `CEngineSubPrimitiveText_CompositeScalarDeletingDestructor`, `CLandscapeBackgroundPatch_vector_deleting_destructor`, or a class without its owner). No table in a link finds them.

**Rows (17 renamed, 8 constructors and one destructor edited).**

| Row | Name now | Table slot | Unit that emits it |
|---|---|---|---|
| 0x00CE0EC0 | `??_G` of CPersonalScript_GlobalThingsScript::CEndGameBarrier | 0 of 0x012C3434 | 0x00CDFEB0 |
| 0x00D2D900 | `??_G` of CQ_EndGameFocalSitesScript::CPermanentBarrier | 0 of 0x012CC48C | 0x00D2D7B0 |
| 0x00D732C0 | `??_G` of CQ_HangingTreeGoodScript::CHTG_Executioner | 0 of 0x012D29B8 | 0x00D73220 |
| 0x00E5FCB0 | `??_G` of CV_BodyGuardScript::CHenchmanComment | 0 of 0x012E70C8 | 0x00E5F240 |
| 0x00E5FCE0 | `??_G` of CV_BodyGuardScript::CHenchmanRegionEntranceComment | 0 of 0x012E70E4 | 0x00E5F640 |
| 0x00E5FD10 | `??_G` of CV_BodyGuardScript::CHenchmanRegionExitComment | 0 of 0x012E7100 | 0x00E5F880 |
| 0x00EE1BE0 | `??_G` of CV_TravellingHeroesScript::CTH_SnowTroll | 0 of 0x012F42B0 | 0x00EE02C0 |
| 0x00E57A80 | `??_G` of CV_BookCollectingScript | 0 of 0x012E5EFC | 0x00E57AA0 |
| 0x00E37660 | `??_G` of CV_ArcheryCompetitionScript | 0 of 0x012E2EE4 | 0x00E32350 |
| 0x00D9F1A0 | CQ_MinionCampScript::CMC_Minion::OnPredicateFail | 5 of 0x012D6DAC | - |
| 0x00E82940 | CV_FisticuffsClubScript::CFisticuffsClubRing::OnPredicateFail | 5 of 0x012EB02C | - |
| 0x00CDFF50 | CPersonalScript_GlobalThingsScript::CEndGameBarrier::OnPredicateFail | 5 of 0x012C3434 | - |
| 0x00D732A0 | CQ_HangingTreeGoodScript::CHTG_Executioner::OnPredicateFail | 5 of 0x012D29B8 | - |
| 0x00E54990 | CV_BookCollectingScript::Init | 3 of 0x012E5EFC | - |
| 0x0057A253 | CTCInventoryExperience::OnItemSelected | 33 of 0x0124F11C | - |
| 0x00619F30 | CTCInventoryMap::OnItemSelected | 33 of 0x01257A9C | - |
| 0x0072DD10 | CTCInventoryMagic::OnItemSelected | 33 of 0x012668EC | - |

(The script classes are in namespace NScript.)

**Names.** Each address stands once in the exe, in the slot given above (read in the exe). The class follows from the landed constructor that stores the table and from the landed neighbours in it. Exact spelling in the PDBs:
- Ego_r.pdb and FableWin.pdb: 0x00D2D900, 0x00EE1BE0, 0x00E57A80, 0x00D9F1A0, 0x00E82940, 0x0072DD10, 0x00CDFF50, 0x00D732A0, 0x00E54990.
- FableWin.pdb only (one PDB): 0x00CE0EC0, 0x00E37660, 0x0057A253, 0x00619F30.
- Ego_d.pdb only (one PDB): 0x00D732C0, 0x00E5FCB0, 0x00E5FCE0, 0x00E5FD10.

**Thin rows.** The nine deleting destructors and one constructor are Option S include rows (`OPTION_S.tsv`). The nine have A's grant.
- 0x00E57A80 and the constructor 0x00E54310 take 0x00E57AA0. The constructor's own file had a local class with vectors without a destructor, so its `??_G` had other bytes (48, retail 30). The unit defines the constructor, so it stays one definition.

**Edited constructors.** Seven move from local vector, base and owner models to the shared script headers, so that the `??_G` they emit calls retail's destructors. Before, the local vector had no destructor and the call of `~vector<CScriptThing>` 0x008AC970 was missing.
- 0x00CDFEB0 and 0x00EE02C0 have the text of ~CScriptThing (0x004AA840) behind the constructor, so that their `??_GCScriptThing` is IDENTICAL to the home 0x004AB170. The opt-in FABLE_RETAIL_CSCRIPTTHING_INLINE_DTOR does not fit: it makes the copy constructor inline too, and retail calls it.
- 0x00E32350 gets the inline ~CTimer of the home row 0x00E37680. Its copy of ~CV_ArcheryCompetitionScript had 55 bytes instead of 75, and 0x00E37660 would call that copy. Now it is IDENTICAL.
All eight match as before.

**The three rows whose tables had wrong entries.** The class table that a constructor emits names every slot, so the slot functions must carry the names the table gives them.
- 0x00CDFF50 and 0x00D732A0 move from local models to the shared script headers and take the private virtual spelling of both PDBs. 0x00CDFF50 calls ~CScriptThing 0x004AA840 by its name.
- 0x00E54990 was spelt as a non-virtual member (`QAE`); both PDBs have it public virtual (`UAE`). Its local class goes.
- 0x00E57AA0 (name unchanged, implicit as before) takes its class from engine/CV_BookCollectingScript.h: with its local model the table 0x012E5EFC had wrong slots.

**Size of CV_BookCollectingScript.** The shared header gives the class 0xC8 bytes by default and 0xB8 with the new opt-in. Retail allocates 0xB8: Alloc pushes it at 0x00E57A50. One landed row includes the header with the default size, 0x00E54E90 (CBS_Teacher::Main), and it uses only members below +0xA0, so its code is right.
The default is wrong for every includer; changing it is a follow-up, not part of this kit.

**Headers.** Seven add-only opt-ins, off by default; only the sixth changes a layout:
- engine/CPersonalScript_GlobalThingsScript.h `FABLE_RETAIL_CPERSONALSCRIPT_GLOBALTHINGSSCRIPT_CENDGAMEBARRIER_OVERRIDES`: slots 2 and 5 of CEndGameBarrier.
- engine/CV_TravellingHeroesScript.h `FABLE_RETAIL_CV_TRAVELLINGHEROESSCRIPT_SNOWTROLL_CTOR`: constructor and slots 2 and 5 of CTH_SnowTroll.
- engine/CTCInventoryExperience.h `FABLE_RETAIL_CTCINVENTORYEXPERIENCE_ONITEMSELECTED` and engine/CTCInventoryMap.h `FABLE_RETAIL_CTCINVENTORYMAP_ONITEMSELECTED`: the slot 33 override.
- engine/CQ_MinionCampScript.h `FABLE_RETAIL_CQ_MINIONCAMPSCRIPT_CMC_MINION`: the nested CMC_Minion and OnMinionKilled.
- engine/CV_BookCollectingScript.h `FABLE_RETAIL_CV_BOOKCOLLECTINGSCRIPT_OVERRIDES`: the overrides of its table, and the members at retail's offsets (0xB8 bytes).
- engine/CV_ArcheryCompetitionScript.h `FABLE_RETAIL_CV_ARCHERYCOMPETITIONSCRIPT_REGISTERMAIN`: the slot 1 override.

**Copies.** `logs/ALLCOPIES.txt`: the kit's objects gain copies of landed homes; 68 are IDENTICAL. The other four lines are one copy, in `PK_DEBT.tsv`: `??_GCCharString` in 0x00E57A80 and 0x00E54310 (30 bytes; the homes 0x004509F8 and 0x00CD22A4 have 28). Nothing in the object refers to it, and it is equal to the copy in the landed 0x00E57AA0, which the row includes. __OUTSIDE__
Copies in kit rows that differ from retail's home (one.py's NEQ lines of every row): only 0x00E54990, all pick-any and of the same size as at HEAD. Called by its own code: `vector<bool>::resize` (85 bytes, home 0x00467686), `vector<CCharString>::erase` (104, home 0x0043336A) and `resize` (66, home 0x0043332C). Not called: `vector<bool>::erase` (58, home 0x004676BB) and `vector<CCharString>::resize(n)` (40, home 0x0049B760).

**Home changes, strong -> pick-any.** The nine deleting destructors. Homes: 0x00CE0EC0, 0x00D2D900, 0x00D732C0, 0x00E37660, 0x00E57A80, 0x00E5FCB0, 0x00E5FCE0, 0x00E5FD10, 0x00EE1BE0 (9).

**EXPECTED_MOVES (__NM__).** __MOVES__

**Tests.** Unchanged, except 0x00D732A0's, which included the old name of the row.
- 0x00D732A0, before: one call of operator=, `this` = script +0x9C, the exact text, the failed flag at +0x4B still 0 at the call and 1 after it.
  Now: the same five checks, and the other bytes of the script and the entity's owner pointer stay as they were. The row function is still linked, not copied.
- The tests of 0x00CDFF50 and 0x00E54990 check a copy of the function in the test, not the row's object. That is so at HEAD and is not changed here.

## Landing

- Queue subject: land: B_SCRIPT_SLOTS_1, nine deleting destructors of script classes and eight slot methods get their own names, 27 rows
- Body: 27 rows, seven add-only header opt-ins. After B_VECMEMBERS_1 (both edit engine/CTCInventoryExperience.h).
