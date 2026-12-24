# C_STRINGS_3: 15 rows called "Pair::Destroy" are destructors of eleven classes and their _Destroy

Account C link-first kit, plan C3 (link_first/agents/C/plans/C3), group G02, fourth part. Every row's own function keeps its bytes. One new shared header.

**Problem.** Thirteen landed rows had one and the same name, `Pair::Destroy`: functions that destroy two strings at two offsets. Two more, 0x00566530 and 0x00CB6400, had other made-up names.

**Fix.** Account B found the classes (K_PAIRDTOR). Each row now holds the real class from the shared header.

| Row | Is |
|---|---|
| 0x004A8FB0, 0x004ABC00 | ~CAtmosCopyInfo; _Destroy of it |
| 0x004AF240, 0x004B83B0 | CQuestManager::~CQuestCard; _Destroy of it |
| 0x004B65C0 | NQuestManager::CRuntimeQuestPersistence::~CPersistInfo |
| 0x004FAD50 | ~CThingAICreatureInit |
| 0x00525DF0 | ~CThingTypeInit |
| 0x00564890, 0x00566550 | CTCHeroOnlineScoreboard::~CClanMember; _Destroy of it |
| 0x00566530 | _Destroy of CTCHeroOnlineScoreboard::CClanInfo |
| 0x006F8FC0 | CSymbolMap::~CSymbolInfo |
| 0x00754B90 | ~CEnginePrimitiveAttachmentInfo |
| 0x007699E0 | _Destroy of ParticleAndEndPoints |
| 0x00CB6000, 0x00CB6400 | ~pair<CCharString,CScriptInfo>; _Destroy of it |

The destructors are the compiler's: the class declares none, and an object in an unnamed namespace makes the compiler emit it. That object is marked `Fidelity: scaffolding, not retail` (form of the owner's decision of 2026-12-19). Ego_r.pdb and FableWin.pdb flag all of them as compiler-generated.

**The new header.** engine/CAtmosCopyInfo.h holds one class. Its type record is in Ego_r.pdb and in FableWin.pdb, with the same three members in the same order; the offsets and the 12 bytes are those of Ego_r.pdb.

| Member | Type | Ego_r.pdb | FableWin.pdb |
|---|---|---|---|
| DVDFileName | CWideString | +0 | +0 |
| HDFileName | CWideString | +4 | +8 |
| EntryID | long | +8 | +16 |

FableWin.pdb is the debug build: its CWideString has 8 bytes, so the class has 20 there. Fable.exe has the 4-byte strings: 0x004A8FB0 destroys the ones at +4 and +0. The build tool reads changed headers only, so the new file stood in a local commit of the build tree while the kit was built, never pushed and dropped afterwards. FILES.tsv has it as `add`, and pre-check and gate take it from the stage.

**Evidence, strong and weak.**
- 11 names are in a PDB. The other four are _Destroy instantiations for these classes.
- 0x004AF240 and 0x004B65C0 have the same code, and nothing in Fable.exe calls or points to either. Only their place among the functions of their object file tells them apart. In FableWin.pdb, quest_manager.obj has ~CBoast as function 39, ~CQuestCard as 54 and ~CPersistInfo as 222. Fable.exe has the three in the same order: 0x004AF220, 0x004AF240, 0x004B65C0. This is the weakest pair.
- 0x00754B90 is named after FableWin.pdb: ~CEnginePrimitiveAttachmentInfo is function 71 of tc_look.obj. Two signs lead to it. The row ends the CTCLook unit in Fable.exe, and the class has its two strings at +0x04 and +0x0C (Ego_r.pdb), where the row destroys them. No other destructor of tc_look.obj does that: the rest belong to CTCLook, CEnginePrimitiveStaticMesh, CEnginePrimitiveMorphedStaticMesh (a vector at +0x4C and a set at +0x5C), CDefPointer and library templates.
- DESCRIPTIVE.tsv has no line. The names of plain standard library templates get no line there (the tracker state for them is agree_std).

**Bytes.** Every row's own function was compiled and compared with Fable.exe: the bytes with the relocation fields masked, and the length. All 15 are equal. This is a stronger check than the plan's `source_a` column, which only says that the relocations could be mapped.

**Counts.** Entries 196, 231, 239, 247 and 260 of plan C3 (247 and 260 also have rows in C_STRINGS_1).

**Tests.** The behaviour tests of all 15 rows pass. The test of 0x00566530 is new: it checks the three members and their order.

**Copies.** No copy in the kit's objects differs from a landed home, and no landed row outside the kit has a differing copy of a new name. Step 6b read 323 objects outside the kit. 106 of them hold copies of the new names, all identical to their homes (comdat_cmp.py): ~CSymbolInfo 27, ~CPersistInfo 25, ~CThingAICreatureInit 20, the pair of 0x00CB6000 15, ~CQuestCard 9, ~CEnginePrimitiveAttachmentInfo 4, ~CAtmosCopyInfo 2, ~CClanMember 2, ~CThingTypeInit 1, and _Destroy of 0x007699E0 1.

**Selection changes (step 7d).** All 15 rows turn from NODUPLICATES to ANY.

- Implicit destructors (HOME_CHANGE.tsv, MAY list of home_change.py): 0x004A8FB0, 0x004AF240, 0x004B65C0, 0x004FAD50, 0x00525DF0, 0x00564890, 0x006F8FC0 and 0x00754B90. The class records of Ego_r.pdb and FableWin.pdb mark each of them compiler-generated (method attributes 0x103), and none stores a class table.
- Template instances: 0x004ABC00, 0x004B83B0, 0x00566530, 0x00566550, 0x007699E0 and 0x00CB6400 (std::_Destroy), and 0x00CB6000 (the destructor of a std::pair).

**Files of the kit.** LEFT.tsv has 14 lines, and nothing is left behind. Thirteen say that the old own name `Pair::Destroy` stands as text in other rows too, so the builder deleted nothing for it; RESIDUAL_OK.tsv answers them. The last one says that 0x00CB6400 had no own name in self_symbols.tsv, only a plain C name in its Leaf line; SELF_SYMBOLS.tsv gives it one.

**Checks.** Behaviour tests on the staged kit: 15 PASS (logs/kit_tests.log). Call targets: logs/calltargets.log. Steps 5 and 6b on all rows before the gate: logs/step5_6b.log. Pre-check: logs/precheck.log. Full gate: logs/land_check.log.

**Not checked.** The game was not run.

**Names this kit helps to close.** 0x0099EAE0 (~CCharString): twelve callers of account A's list. 0x0099B510 (~CWideString): 0x004A8FB0, 0x004ABC00, 0x00564890 and 0x00566550.

**One more name closes (added by account A, 2026-12-24).** 0x0099B510, ~CWideString, moves from split_fixable to agree_pdb: 0x004A8FB0 held its last other spelling, `?Release_0099b510@Part@@QAEXXZ`, once kits had landed that were still waiting when this one was built. EXPECTED_MOVES.tsv has the line.

## Landing

- Queue subject: land: 15 rows called Pair::Destroy are the destructors of eleven classes and their _Destroy
- Body: thirteen functions stood under one made-up name. Each is the destructor of a real class with two strings, or the library function that calls it. The function of every row keeps its bytes. engine/CAtmosCopyInfo.h is new, from the layout of Ego_r.pdb.
