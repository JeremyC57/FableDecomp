# K_SCANINCL CThing::IsIncludedInThingScans and two search templates: READY, 7 rows; graded and tested 2026-12-23 (SR29)

CThing::IsIncludedInThingScans and two search templates, with their callers. No header edit, 7 rows. Lands after B_CALLERNAMES_4 (p9_b7/kc4) and after K_THINGOFFSET.

- **0048bc40** = `CThing::IsIncludedInThingScans() const` (Ego_r.pdb, FableWin.pdb). Strong becomes pick-any.
- **00518850** = `CThingSearchTools::GetAllThings<CThing, vector<const CThing*>, CFilter_Bind3<CThingFilter_IsInQuestOrNullQuest, CThingFilter_HasTC, CThingFilter_InArea> >`: an instance of the shared engine/CThingSearchTools.h (it had the private class CThingSearchToolsMethods).
- **006ae830** = `CThingSearchTools::GetAllLeafThings<CThingAICreature, list<CThingAICreature*>, CThingFilter_None>`; calls PeekTypeList 0049c780 by its PDB name. Its caller **006ac140** CThingPlayerCreature::ResetThingReactions binds it (text: the one that kc4 dropped because this home was missing).
- **0050a650** CWorldMap::GetMapNavigationAreaInit: kc4's text of the row with the shared CFilter_Bind3 and CThingFilter_IsInQuestOrNullQuest instead of the local ones; its used copy of 00518850 is EQUAL then. Only additions against kc4: no other function of the object changes.
- **005fd1d0** CTCInventoryMap::FindTeleportsForActiveRegion: calls 00617780 and 00618550 by the names of their homes.

- **006691c0** `CThingCreatureBase::ClearAttackedByCreature()`: added on 2026-12-23. The new 006ac140 emits an unused pick-any copy of it, and the home was strong (LNK2005). The body cannot be hidden: with FABLE_FORCEINLINE VC7.1 still emits the copy, and with a declaration the row would call it, where retail has it expanded. So the home takes the landed opt-in FABLE_RETAIL_CTHINGCREATUREBASE_CLEARATTACKEDBY_BODY too (body in the class; a marked harness emits it). **Strong becomes pick-any, needs the MAY list.** Evidence: obj_homes.py says INLINE (home from thing_creature_base.obj in all three builds, place 006ac140 from thing_player_creature.obj); inline_places.py 006691c0:006ac140 says FOUND (00a01b10 00a01b50 00a01b90 00a01c10 0123e7d8). The copy in 006ac140 is EQUAL (69 bytes).

Copies of 0048bc40's name: 109 landed rows hold one that differs. 105 behave the same: every value of the state byte with three fillings of the other bytes was run against retail (checker and result: SR29/p4/ex.py, ex_si.txt); gate lines in ORIG_OPEN/K_SCANINCL_DIFFCOPY_REF.tsv; three of them are used (0064dd9a 00659800 0065f744, 25 bytes, as at HEAD). The other four read a wrong byte: 005064c0 is cured by kc4, 00917050 009170b0 009652c0 by K_THINGOFFSET. Hence the order.
Used differing copies in 0050a650: the five that HEAD has, byte for byte (homes 00517cb0 00517ba0 00518340 005185f0 00518900). None is new.
Closes by OPEN.tsv: 0048bc40 00518850 006ae830.
After this kit 0049c9b0 can become an include row of 004a3740.
Claimed by B: all seven. 006691c0 is on A's MAY list since 2026-12-23 18:43: one HOME_CHANGE.tsv line for it.

Rows (7):

- 0048bc40 `<plans>/src4/0048bc40.cpp`: MATCH; test PASS; new self ?IsIncludedInThingScans@CThing@@QBE_NXZ
- 00518850 `<plans>/src4/00518850.cpp`: RELOCATION_MATCH; test PASS; new self ??$GetAllThings@VCThing@@V?$vector@PBVCThing@@V?$allocator@PBVCThing@@@std@@@std@@V?$CFilter_Bind3@VCThingFilter_IsInQuestOrNullQuest@@VCThingFilter_HasTC@@VCThingFilter_InArea@@@@@CThingSearchTools@@QBEXABV?$CFilter_Bind3@VCThingFilter_IsInQuestOrNullQuest@@VCThingFilter_HasTC@@VCThingFilter_InArea@@@@AAV?$vector@PBVCThing@@V?$allocator@PBVCThing@@@std@@@std@@@Z
- 006ae830 `<plans>/src4/006ae830.cpp`: RELOCATION_MATCH; test PASS; new self ??$GetAllLeafThings@VCThingAICreature@@V?$list@PAVCThingAICreature@@V?$allocator@PAVCThingAICreature@@@std@@@std@@VCThingFilter_None@@@CThingSearchTools@@QBEXABVCThingFilter_None@@AAV?$list@PAVCThingAICreature@@V?$allocator@PAVCThingAICreature@@@std@@@std@@@Z
- 0050a650 `<plans>/src4/K_SCANINCL/0050a650.cpp`: RELOCATION_MATCH; test PASS; self stays
- 006ac140 `<plans>/src4/006ac140.cpp`: RELOCATION_MATCH; test PASS; self stays
- 005fd1d0 `<plans>/src4/005fd1d0.cpp`: RELOCATION_MATCH; test PASS; self stays
- 006691c0 `<plans>/src4/006691c0.cpp`: RELOCATION_MATCH; test PASS; self stays

Names that become equal to the original (4): 0048bc40 00518850 00617780 006ae830.

Lines table: `<plans>/K_SCANINCL_lines.tsv` (7 self, 7 source, 7 test, 4 call, 4 move, 3 stays_open). lmpre.sh: 0 new models, OK. closes.py: no name that is right today becomes split.
