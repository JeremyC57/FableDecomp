# LF6_STLDTOR_1: Five STLport constructor / destructor rows become explicit instantiations of the shared container header under their PDB spellings

LF6 link-first hand kit (group 2, wrong bindings). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF6_STLDTOR_1.tsv`, `logs/edits.patch`). Built at 69d0b27a88. Gated at 69d0b27a88: `KIT_LF6_STLDTOR_1_GATES_PASS` (`logs/land_check.log`).

**Rows (5).** 0x00514350 `??0?$vector@PAVCThingAICreature@@V?$allocator@PAVCThingAICreature@@@std@@@std@@QAE@ABV01@@Z` (was `??0?$vector@VCUnprovenElement_00514350@@V?$allocator@VCUnprovenElement_00514350@@@std@@@std@@QAE@ABV01@@Z`), 0x0075F6C0 `??1?$list@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@QAE@XZ` (was `?clear@list_T_0075f6c0@std@@QAEXXZ`), 0x0041971E `??1?$vector@MV?$allocator@M@std@@@std@@QAE@XZ` (was `?ReleaseFirstMember_0041971e@CFirstMemberOwner_0041971e@@QAEXXZ`), 0x004DCFBB `??1?$vector@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@QAE@XZ` (was `?ReleaseFirstMember_004dcfbb@CFirstMemberOwner_004dcfbb@@QAEXXZ`), 0x0056D490 `??0?$vector@PAVCMenuEntry@NUISystem@@V?$allocator@PAVCMenuEntry@NUISystem@@@std@@@std@@QAE@ABV01@@Z` (was `??0?$vector@PAVCQuestMenuEntry_0056d490@@V?$allocator@PAVCQuestMenuEntry_0056d490@@@std@@@std@@QAE@ABV01@@Z`).

**Headers.** None changed. Each row explicitly instantiates stlport/fable_containers.h: the copy constructors of vector<CThingAICreature*> and vector<NUISystem::CMenuEntry*>, list<CCharString>'s destructor (FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE keeps _List_base::clear, its own row 0x0075F580, a call as retail) and the size-mode destructors of vector<float> and vector<C3DVector> (the rows keep HEAD's optimize("s"), now ahead of the includes so the instantiated body is the size-mode one).

**Route A** (coordinator ruling 2026-12-19: an explicit instantiation from the shared header; not rule 3).
**Was.** 0x00514350 and 0x0056D490 instantiated the copy constructor over the placeholder element CUnprovenElement_00514350 and the made-up CQuestMenuEntry_0056d490*; 0x0075F6C0 was a local list stand-in (list_T_0075f6c0); 0x0041971E and 0x004DCFBB were made-up CFirstMemberOwner_<addr>::ReleaseFirstMember views.
**Callee pair (HAND, LEAFEQ).** 0x0075F6C0 now calls 0x0075F580 under ?clear@?$_List_base@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@QAEXXZ (already bound there, witness 0x00CDDCB0) instead of the stand-in ?clear@list_T_0075f6c0@std@@QAEXXZ.
**Oracle names.** 0x00514350's auto-re-candidates name std::vector::vector becomes std::vector<CThingAICreature*>::vector; 0x0056D490's std::vector<CQuestMenuEntry_0056d490*>::vector becomes std::vector<NUISystem::CMenuEntry*>::vector.
**Tests.** The rows keep their HEAD tests.
**Gate numbers.** step 5 pk_all NEQ 0 gained (EQ 0, NOADDR 47); step 6b 5 row objects, 0 clashes, 0 HEAD debt, 5 new selves, 181 objects outside the kit define them, 181 of those copies identical; step 7d LEAFEQ PASS on 0x0041971E, 0x004DCFBB, 0x00514350, 0x0056D490, 0x0075F6C0; step 7b owner link 0 LNK2005 gained; step 8 moves 4 expected 4.

**Oracle names (2).** ORACLE_EDITS.tsv sets the auto-re-candidates name of 0x00514350 (`std::vector::vector` -> `std::vector<CThingAICreature*>::vector`), 0x0056D490 (`std::vector<CQuestMenuEntry_0056d490*>::vector` -> `std::vector<NUISystem::CMenuEntry*>::vector`).

**Link items cleared (5).** group 2 wrong bindings: each row now defines the spelling its retail callers bind (they bound pick-any copies in 0x00502E90, 0x0056AD40, 0x00CDDCB0, 0x0043A570 and 0x004E3325).

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (4).** 0041971e split_fixable -> agree_pdb; 004dcfbb split_fixable -> agree_pdb; 00514350 split_fixable -> agree_pdb; 0075f6c0 split_fixable -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: Five STLport constructor / destructor rows become explicit instantiations of the shared container header under their PDB spellings, 5 rows, 4 tracker moves (LF6 kit LF6_STLDTOR_1)`
- Body: `Link-first group 2: the copy constructors of vector<CThingAICreature*> 0x00514350 and vector<NUISystem::CMenuEntry*> 0x0056D490, list<CCharString>'s destructor 0x0075F6C0 and the vector<float> / vector<C3DVector> destructors 0x0041971E / 0x004DCFBB were stand-ins under made-up spellings, so their callers bound pick-any copies elsewhere. Each is now an explicit instantiation of the shared stlport/fable_containers.h member under its Ego_r/FableWin spelling. Built at 69d0b27a88: 4 moves expected (split_fixable -> agree_pdb).`
