# ED1: resume point, written by main on 2026-12-24 about 02:55 UTC
The user paused the agents; ED1 then stopped at the account's usage limit before it could write this. STATE_ED1.md (last lines) is ED1's own and is the better source.
1. E1_CALLS_3 (84 rows): the build was running by itself (lanes/ED1/run_C3.log, build_E1_CALLS_3.log) and may end alone; look at the log, then finish_pre, tests, ownlink.sh, README, hand over.
2. E1_THIN_3 (27 rows): inputs in THIN_3, README draft written; not built.
3. DEL_3 (eleven constructors with RS2's table text, thin rows, six homes): implicit forms written (imp_forms.py, pairs.txt); not compiled.
4. E1_TABDTOR_2: inputs in TABDTOR_2; not built. C_TCHOMES_1 has landed.
5. Then the SIG kits (SIG_4 with 0x00857F30 early: its header goes back to C afterwards), CALLS_4, CALLS_5, PTR kits, as in STATE_ED1.md.
E1_CALLS_2 stands in the landing queue.
ED1 SIG_3: 00b9ab30/00b94d30/00bacdd0 (AddPrimitive) went to C on 2026-12-24; take them out of SIG_3 before it is built
2026-12-24 06:25: given to C, take out of every plan: 00c40450 00c43570 00c52a80 00c6adb0 (SDK names), 00871250 005d9380 005d9bf0, headers engine/CCreatureActionBase.h and engine/CTCInventoryItem.h

# 2026-12-24 09:46 UTC: ED1 ENDED BY THE OWNER ("end ED1 for now"). Written by main. Do not wake it without the owner's word.
- Landed: E1_CALLS_3 e3c039524f.
- E1_THIN_3 (24 rows; 00c45030 and 00c55660 out, sound range is C's): build had just started, stopped with it. Inputs in THIN_3; the edits as they stood in the worktree: THIN_3/inflight_0945.patch (base 76b472de46). MAY list has 004ad960 and 00550800; conditions for the README in main's message (which member of which owner 004ad960 is called on; 004c2f50 as the inline place of 00550800).
- E1_CTORDTOR_1 (DEL_3: 12 constructors, 12 deleting destructors, 6 destructor homes): trial 30 of 30 equal, class tables OK, not built. The six homes are on the MAY list. README must prove the class of each address, member offsets, copies of the deleting destructors, 007fec60 (51 against 47 bytes).
- INLINE kit: 0070c0d0 + 006a4df0 stay strong; look in Fable.exe whether 0070d940 0070e2a0 0070e520 0070fe30 / 00854dd0 call or inline; callers 00753930 008445a0.
- E1_TABDTOR_2, SIG kits (SIG_4 first, 0x00857F30), CALLS_4, CALLS_5, PTR: as in STATE_ED1.md.
- Not ED1's any more: sound range 00C00000-00C8FFFF, 00783020 00783090 00783110 00783850, 00b9ab30 00b94d30 00bacdd0, 00871250 005d9380 005d9bf0, headers CItem.h CSoundEventManager.h CString.h CCreatureActionBase.h CTCInventoryItem.h CScriptThing.h.
- E1_THIN_3's first build stopped with AssertionError ('004ad960', '-') in the catalog step (lanes/ED1/run_T3.log): look at its CATALOG_EDITS / LABELS line first.
- also C's: libpk/CSoundSystemOwner.h, libpk/CAudioFormat.h
- given to C 10:20: 00c449c0 00c448a0. The deleting destructors 00419365 0041977d 00455e90 0045c523 can follow once C_IPTR_1 is landed (their destructors have the PDB names then).
- C_IPTR_1 landed bbbf8c918a: the four deleting destructors are free to build (offered to C).
- 10:3x: 00419365 0041977d 00455e90 0045c523 given to C (take 00455e90 0045c523 out of DEL_1).
- 10:4x: 00c43b30 00c418c0 00c42dd0 given to C (SDK group).
- 00412d20 given to C (C_R3PLAIN_1).
- SIG_2: 004fe510 and 00820c90 are C's (R2_PLAIN_3, same target name ApplyScriptedMapBrush(const CCharString&, bool)): drop them from SIG_2 or build on C's text. SIG_3: 00baba70 changed with C_PRIMHOMES_1.
- 008d81f0 and engine/CCodaSource.h given to C.
- 00455e39 and engine/CSimVoice.h given to C (C_SIMVOICE_1); DEL_1 loses 00455e90 0045c523 and their constructors.
- 00757930 (out of CALLS_5) and 00757870 are C's (C_R3PLAIN_4). C may take rows of CALLS_4 and CALLS_5 as callers of a name it changes: check the claims file before building either.
- 00c43390 and engine/CCodaContext.h: C's (sound SDK kits).
- engine/CMap.h: C adds SIG_2's switch FABLE_RETAIL_CMAP_SCRIPTEDMAPBRUSHES (or a decl switch) with R2_PLAIN_3: re-cut SIG_2 on it. engine/CTCCombat.h and the nine headers of C's entry 11:32 are C's.
- CHECK BEFORE EACH KIT (from C, 2026-12-24): old name in a PDB and new name in none: look at the home first ($S/oldpdb.py, copy in keep/). Run over 2,217 changes of ED1 and ED2: no landed mistake. Open: **SIG_1, 006c78b0**: CPersistTraits<pair<long, COpinionDeed*>>::TransferOut: FableWin.pdb has the old form (QAE, reference), the plan's new form (QBE, const pointer) is in no PDB: prove it or drop it. PAIR_756 (list -> _List_base) is the usual STLport form.
- 006579b0 and ED2's 0064e8dc 0064ed06 00658240 01224100 00651a7e: C's.
- 00640050 00487cf0 and engine/CDisplayViewManager.h: C's (C_R3HDR_1).
- 0048a070 007d79a0 007d5f10 and engine/CPlayer.h: C's (C_R3HDR_1).
- WRONG NAMES IN THE SAVED LISTS (C, 2026-12-24, confirmed in Fable.exe): 0045326d and 0045324f are map<...>::map(), not CHeroAbilityStatWeight / CHeroAbilityStatPackage; the class constructors are their callers 0045368c and 00453698. Lines taken out of DEL_2/cand.txt and CALLS_5. Before DEL_2 or CALLS_5 is built: for every ??0Class in them look whether the function only hands on to one other constructor or is itself a container's constructor.
- C has the map constructor chains (C_MAPCTOR_1, _2). DTOR_2: 00455cd1 00456f71 00458c19 00459bb6 change there first (calls to the map constructors); cut DTOR_2 again on the landed text.
- OWN_2, 004d559d: calls 0047df8a as ??0CTCInGameMenu@@QAE@AAVCThing@@@Z (reference, both PDBs; C respells the home in C_MAPCTOR_1: build OWN_2 after it). Own name: ?Alloc@CTCInGameMenu@@SIPAVCTCBase@@AAVCThing@@@Z (both PDBs, static member).
- SIG_1 (2026-12-24 14:3x): 0047df8a, 0059eb0c and their callers 004d559d, 004d3075 taken out of edit.py and the lists: C does them in C_MAPCTOR_1/_2. 0056ac10 and 006ddae0 stay (reference in both PDBs, as plan.tsv has it).
- DEL_1 (2026-12-24 15:2x): 007108e0 went to C_NONAME_3 (with its callee 00710900 = ??1C3DAnimationTransitionState@@UAE@XZ, NOT ??1CHitLocation as ALLRS6/HAND.tsv line 841 has it). The whole of DEL_1 and SIG_1 is offered to C: look for a claim line before building either.
- SIG_1 to SIG_4 are C's as a whole (2026-12-24 15:2x, claim line of 224 rows + 00857520). Do NOT build them. 004d29e1 004d2e44 004d36ce are out of OWN_2 (SIG_1 names them). DTOR_2 shares 006e7630 with them: cut DTOR_2 on the landed text.
- GROUP_1 (6 rows), 006922e0 and 0097fa00 are C's (2026-12-24 15:5x): do not build GROUP_1; TABDTOR_2 needs its names and waits for C's landing.
- DEL_3 and THIN_3 (52 rows), and every deleting destructor of agents/C/plans/SDD_NAMES.tsv, are C's (2026-12-24 16:4x). Do NOT build them. Left for ED1: CALLS_4, CALLS_5, OWN_1, OWN_2, DEL_2, DTOR_2, TABDTOR_2 (after C_GROUP_1), PTR kits, INLINE.
- CALLS_4 and CALLS_5 (74 rows) and the ALLOC_ARG rows are C's (2026-12-24 16:5x). Do NOT build them. 00440d40 and 00656f6d are out of DEL_2. Left for ED1: OWN_1, OWN_2, DEL_2 (22 rows), DTOR_2, TABDTOR_2 (after C_GROUP_1), PTR kits, INLINE.
- CCPY_1 (48) is C's (2026-12-24 16:5x). C may claim PTR_1, PTR_2, SETPTR_1, OWN_1, OWN_2, DTOR_2, TABDTOR_2 and DEL_2 without asking: read COORDINATION_CLAIMS.tsv before building ANY of them.
