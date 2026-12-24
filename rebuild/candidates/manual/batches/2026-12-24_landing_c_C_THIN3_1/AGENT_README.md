# C_THIN3_1: 18 rows become thin rows of files that already hold their function

Account C kit (builder CB3), from the draft THIN_3 of A's editor ED1, cut again on today's text. 22 rows and 2 tests: 18 thin rows, and four rows with their own text: 0x004AD960, 0x004AE080, 0x006DDB80 and 0x008D7DE0. One shared header gets an opt-in, off by default: engine/CTCTrophy.h, `FABLE_RETAIL_CTCTROPHY_HASFRAMEUPDATE`. No compiler flag changes. Built with `respell_batch.py prep / build` (`--model`, `--hand`) at 8d2f00c344, gated at b1c24dfa9a. No row is joined: `OWNERS.tsv` has the 22 rows only.

**1. The homes 0x004AD960 and 0x00550800 go from strong to pick-any** (`HOME_CHANGE.tsv`). All outside objects are identical: step 6b compared the copies in the landed objects outside the kit with Fable.exe.

- **0x004AD960 `~CBulletTimeManager`.** Ego_r.pdb and FableWin.pdb both flag it as compiler-generated, it stores no class table, and the implicit form matches. The member with a destructor is `BulletTimeInfoMap` at +0x00, so the code is that of the map's destructor. Which function it is: Fable.exe has this code three times over the same tree (all three call 0x004AA650). Two are landed: 0x004AC4E0 `~_Rb_tree` and 0x004AD1D0 `~map` of `map<void *, CBulletTimeManager::CBulletTimeInfo>`. The linker keeps one copy for each name, so the third is another function. FableWin.pdb (one PDB) has `??1CBulletTimeManager@@QAE@XZ` in world.obj, and the compiler writes exactly these three out of line for `CWorld::Init` (0x004A6E30). Its place: member `PBulletTimeManager` (+0x68) of `CWorld`. Nothing calls 0x004AD960 directly; `boost::checked_delete<CBulletTimeManager>` (0x004AE080), called by `CWorld`'s destructor at 0x004A6CAD with that member, has it inline. The row uses the shared engine/CBulletTimeManager.h and a helper in an anonymous namespace that is never called; it is no thin row of 0x004A6E30, because that object also holds an unused copy of 0x00429BF9 with other bytes than Fable.exe.
- **0x004AE080, `boost::checked_delete<CBulletTimeManager>`, is in the kit because of this.** (Taken from ED1, no edit found: its list DEL_2 only mentions the row.) Its object holds an unused copy of `~CBulletTimeManager`. The file had its own copy of the STLport tree, so the copy called 0x004AA650 by another name than the home does. The file uses the shared engine/CBulletTimeManager.h now, with the switches that 0x004AD960 also uses: the copy calls 0x004AA650 by the same name, and the function itself keeps its 79 bytes and its call targets.
- **0x00550800 `~CIVCountedPointeeBase`.** Written by hand, but inline in its header: FableWin.pdb (one PDB) has it from definition_manager.obj, which has nothing to do with the class. The inline place in Fable.exe is 0x004C2F50, the deleting destructor of `CEngineMeshEffect`: it holds the body, the store of the class table 0x012354D0.

**2. 0x005938D5 stands in no class table.** It is the deleting destructor of `std::pair<long, CDefPointer<const CContextSensitiveItemDef> >`, a class without a table. FableWin.pdb (one PDB) has the name, and Fable.exe has no call of it.

**3. 0x006DDB80 `~CTCTrophy` is no plain row.** Two thin rows include it (0x00512890 and 0x005142E0), and with its text at HEAD their objects would get a class table of CTCTrophy with 1 of 28 slots. Its file had local copies of `std::list`, `CTCBase` and `CTCTrophy`; it uses the shared engine/CTCTrophy.h now, and the table is right in all 28 slots. The header lacked one override, slot 8 `HasFrameUpdate` (0x006DFA40, FableWin.pdb, one PDB): that is the new switch. The function itself has the same bytes and calls.

**4. Names.** In no PDB: 0x004405D0, 0x0045071A, 0x004519C2, 0x00512890. These are template members: the name is the one that the compiler gives the function in the included file. In one PDB only: 0x00440CB0, 0x004AD960, 0x005142E0, 0x00550800, 0x005938D5.

**5. 0x008D7DE0, the constructor of `CModeRockTrollVulnerable`, included by 0x008E36B0.** Its object held an unused copy of the constructor 0x0073E8F0 of `CAnimFilterOfGroup` with other bytes than Fable.exe (74 against 80), because the length and the text pointer of the string were read under one test. They are read through `GetAsCharArray()` and `GetLength()` now, as in 0x0073E8F0. The copy is equal, and the function itself keeps its bytes and calls.

## 1. Problem and change

**Problem.** These rows had a file of their own with an invented wrapper, a list class named after its address or an `operator delete` text around the body. In Fable.exe the compiler makes each of these functions where a class table or a container is used, and a landed file already holds it under its real name.

**Change.** Each row includes that file and has no code of its own. The file's object holds the function with the bytes and the call targets of Fable.exe. The included files do not change, except 0x006DDB80 (3 above) and 0x008D7DE0 (5 above).

| Row | Name at HEAD | Name now | PDB | `??_E` in | Included row |
|---|---|---|---|---|---|
| 0x004405D0 | `?CActiveFile_OnReadFinished@@YIXPAUCActiveFile@@@Z` | `??1?$_List_base@VCScriptScreenText@NPlayerGui@@V?$allocator@VCScriptScreenText@NPlayerGui@@@std@@@std@@QAE@XZ` | - | - | 0x0043A570 |
| 0x00440CB0 | `?CActiveFile_OnReadFinished@@YIXPAUCActiveFile@@@Z` | `??1?$list@VCScriptScreenText@NPlayerGui@@V?$allocator@VCScriptScreenText@NPlayerGui@@@std@@@std@@QAE@XZ` | FableWin | - | 0x0043A570 |
| 0x0045071A | `?LTextTreeWalkThrough_BuildTreeArray@@YIXPAUCTree@@PAXPAUNode@@@Z` | `?_M_erase@?$_Rb_tree@W4EWorldMapNameGraphic@@U?$pair@$$CBW4EWorldMapNameGraphic@@K@std@@U?$_Select1st@U?$pair@$$CBW4EWorldMapNameGraphic@@K@std@@@3@U?$less@W4EWorldMapNameGraphic@@@3@V?$allocator@U?$pair@$$CBW4EWorldMapNameGraphic@@K@std@@@3@@std@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBW4EWorldMapNameGraphic@@K@std@@@2@@Z` | - | - | 0x00450F50 |
| 0x004519C2 | `?dtor_004519c2@@YIXPAUCActiveFile@@@Z` | `??1?$_Rb_tree@W4EOpinionDeedType@@U?$pair@$$CBW4EOpinionDeedType@@_N@std@@U?$_Select1st@U?$pair@$$CBW4EOpinionDeedType@@_N@std@@@3@U?$less@W4EOpinionDeedType@@@3@V?$allocator@U?$pair@$$CBW4EOpinionDeedType@@_N@std@@@3@@std@@QAE@XZ` | - | - | 0x00453465 |
| 0x00457DE7 | `?CSpecialAbilitiesSummonSpellDef_scalar_deleting_destructor@@YIPAXPAVCSpecialAbilitiesSummonSpellDef@@HI@Z` | `??_GCSpecialAbilitiesSummonSpellDef@@UAEPAXI@Z` | Ego_d | Ego_r, FableWin | 0x00457DA9 |
| 0x004AD960 | `??1CRetailTree_erase004aa650@@QAE@XZ` | `??1CBulletTimeManager@@QAE@XZ` | FableWin | - | none, own text |
| 0x00512890 | `?CActiveFile_OnReadFinished@@YIXPAUCActiveFile@@@Z` | `??1?$_List_base@V?$CIntelligentPointer@VCThingAICreature@@@@V?$allocator@V?$CIntelligentPointer@VCThingAICreature@@@@@std@@@std@@QAE@XZ` | - | - | 0x006DDB80 |
| 0x005142E0 | `?CActiveFile_OnReadFinished@@YIXPAUCActiveFile@@@Z` | `??1?$list@V?$CIntelligentPointer@VCThingAICreature@@@@V?$allocator@V?$CIntelligentPointer@VCThingAICreature@@@@@std@@@std@@QAE@XZ` | FableWin | - | 0x006DDB80 |
| 0x00550800 | `??1T@@QAE@XZ` | `??1CIVCountedPointeeBase@@UAE@XZ` | FableWin | - | 0x004664FF |
| 0x005938D5 | `?CLandscapeBackgroundPatch_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_G?$pair@JV?$CDefPointer@$$CBVCContextSensitiveItemDef@@@@@std@@QAEPAXI@Z` | FableWin | - | 0x00594697 |
| 0x00743960 | `?CModeDragonStrafe_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCModeDragonStrafe@NCreatureMode@@UAEPAXI@Z` | Ego_r | FableWin | 0x007438A0 |
| 0x00743A40 | `??_GCModeIntangiblePointer_00743a40@@QAEPAXI@Z` | `??_GCModeDragonStrafeBurninate@NCreatureMode@@UAEPAXI@Z` | Ego_r, FableWin | Ego_d | 0x00743990 |
| 0x00746CE0 | `?CTCBed_scalar_deleting_destructor@@YIPAXPAVCTCBed@@HI@Z` | `??_GCTCBed@@UAEPAXI@Z` | Ego_r | FableWin | 0x00746820 |
| 0x0078AFA0 | `?CTCHeroRangedAttacks_scalar_deleting_destructor@@YIPAXPAVCTCHeroRangedAttacks@@HI@Z` | `??_GCTCHeroRangedAttacks@@UAEPAXI@Z` | FableWin | Ego_d | 0x00789BB0 |
| 0x007B9D10 | `?CTCTavernTable_scalar_deleting_destructor@@YIPAXPAVCTCTavernTable@@HI@Z` | `??_GCTCTavernTable@@UAEPAXI@Z` | FableWin | Ego_r | 0x007B8710 |
| 0x007E48C0 | `?CTCWillResponse_scalar_deleting_destructor@@YIPAXPAVCTCWillResponse@@HI@Z` | `??_GCTCWillResponse@@UAEPAXI@Z` | FableWin | Ego_d | 0x007E3C70 |
| 0x007E4C50 | `?CTCCreditsUI_scalar_deleting_destructor@@YIPAXPAVCTCCreditsUI@@HI@Z` | `??_GCTCCreditsUI@@UAEPAXI@Z` | Ego_d | Ego_r, FableWin | 0x007E4A50 |
| 0x008E36B0 | `?CModeRockTrollVulnerable_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCModeRockTrollVulnerable@NCreatureMode@@UAEPAXI@Z` | Ego_r | FableWin | 0x008D7DE0 |
| 0x008E39D0 | `?CModeConversation_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCModeConversation@NCreatureMode@@UAEPAXI@Z` | Ego_r | FableWin | 0x008D9220 |

**Effect, measured on the objects before and after** (every section except debug data):

- The 18 thin rows: the made-up function leaves (0x00550800 also loses the class table and the empty method of its made-up class, 0x00743A40 its two helper functions), and the object is that of the included row. It holds the row's function with the same bytes under its new name.
- 0x004AD960: the old function leaves and `~CBulletTimeManager` comes with the same 66 bytes. The members of the map that it is made of come in too, among them copies of 0x004AC4E0 and 0x004AD1D0, and so do the helper `DestroyAll` and the array form of the deleting destructor that the helper needs. Nothing calls the helper; the linker drops it.
- 0x004AE080: the members of the local tree leave, those of `std::map` come. The copy of `~CBulletTimeManager` keeps its 66 bytes.
- 0x006DDB80: the class table of CTCTrophy has 28 slots in place of 1. An unused copy of the list's `_Destroy` leaves, and two empty container functions come in.
- 0x008D7DE0: the copy of 0x0073E8F0 has the 80 bytes of Fable.exe in place of 74. `GetAsCharArray` and `GetLength` of `CCharString` come in.

**Tests.** The tests of 0x00512890 and 0x005142E0 linked the old free function by name. They now link the row's object and call the row's own function, with the same check: a list with two nodes (each element destroyed with flags 0, both nodes and the head freed in this order) and an empty list. They run the real `clear`, which was a stub before. The object now holds the whole class table of CTCTrophy, so the tests name one function that reports a failure for its other entries.

**Records.** `RENAME.tsv`, `SELF_SYMBOLS.tsv`: the new names. `CATALOG_EDITS.tsv` gives 0x004AD960 its class in the catalog, and `ORACLE_EDITS.tsv` gives seven rows (0x004405D0, 0x00440CB0, 0x004519C2, 0x00512890, 0x005142E0, 0x00550800, 0x005938D5) their name in the candidate list; made-up names stood in both. `DESCRIPTIVE.tsv` removes two lines: the old made-up name of 0x004519C2, and the line of 0x00451159, the `clear` of the same tree as 0x004519C2, from `descriptive_names.tsv`: it is the compiler's name of a container member, and the kit calls it by that name. The tracker counts 0x005142E0 as `split_fixable`, not as settled: two landed callers still use another name (section 4). `RESIDUAL_OK.tsv` has one line written by hand: the old name `?CActiveFile_OnReadFinished@@YIXPAUCActiveFile@@@Z` of four of the rows still stands in comments of eight landed rows outside the kit (0x00451A85, 0x00453406, 0x0045359E, 0x00462595, 0x00462CA2, 0x00471F52, 0x005C1E30, 0x00C167C0), which say what those rows were called before; no line of `reloc_bindings.tsv` has it.

**Comments.** Every row has a `// Leaf:` comment with its new name.

## 2. Evidence

- **Bytes and calls**: the copy in the included row's object equals Fable.exe at the row's address, call targets included.
- **Deleting destructors** (0x00457DE7 and the nine from 0x00743960 on): each address stands once in Fable.exe's data, in slot 0 of the class table that the included constructor stores; the RTTI name in front of the table is the class. Step 6b found no differing copy of them in the landed objects. 0x005938D5 is the deleting destructor of a `std::pair`; no class table names it.
- Checks before the gate, with the kit applied at 712f2f321c: pre-check PASS; step 4: 23 of 23 rows; step 4c: 61 references, 0 BAD; step 4d: 22 rows, 0 differ; step 6b: exit code 0, 0 clashes, 2 strong copies as at HEAD; step 7b (link of the owners' new objects): 0 symbols defined twice that HEAD does not have.
- Class tables, gate step 6: 22 OK. Behaviour tests, `logs/kit_tests.log`: 22 rows, 0 not PASS.

## 3. Counts by list entry

- The kit takes 19 of the 22 rows of ED1's THIN_3.

## 4. Not checked, and left out

- **0x0056A320** (tree destructor of `CTCHeroOnlineScoreboard`'s map): the included file calls `_M_erase` by its real name, and that row (0x00569A80) still has the made-up name `?Erase@CRetailTree_erase00569a80@@QAEXPAUnode@1@@Z`. The two rows and the six other users of 0x00569A80 go into one later kit.
- **0x004302CD and 0x0057988C** (tree destructors): five landed objects hold a copy of the first that differs from Fable.exe (0x004304E0, 0x004317D0, 0x006768F0, 0x009D4E90, 0x00A2CFE0), one holds such a copy of the second (0x009CE180). Nothing uses them, and they are the same at HEAD, but the two homes would turn to pick-any beside them. They go into a later kit that cures the copies first, together with three landed callers that use other names for 0x004302CD: 0x00459E46, 0x004E4552, 0x004E5EEC.
- **Landed callers that use a third name for one of these functions, not touched here:** for 0x004519C2: 0x00456D43 (`?MemberAt3C_dtor@@YIXPAX@Z`); for 0x00512890: 0x0065B598 (`??1CCreaturePointerList@@QAE@XZ`), 0x0065C36E (`??1CPeopleList@@QAE@XZ`); for 0x005142E0: 0x006D58F0 and 0x007BB630 (`?DestructFirstMember_005142e0@@YIXPAX@Z`). They stand in the plan of reader R3.
- The six plain rows of ED1's DEL_1 that were planned for this kit (0x005ED420 0x00637830 0x0074DD90 0x007EEF60 0x008ECE80 0x0091A570) are not in it: the copy in each constructor's object has the bytes of Fable.exe, but calls another destructor.
- The order of functions in a linked image was not looked at.

## Used copies that call a name without a home (NONAME, `usedcopies.py`)

1 in 1 rows, open work. The bytes of the copy equal Fable.exe; the name it calls is defined by no landed row.

| Row | Copy | It calls | Fable.exe calls | At HEAD already |
|---|---|---|---|---|
| 0x004519C2 | `??0?$_Rb_tree@W4EOpinionDeedType@@U?$pair@$$CBW4EOpinionDeedType@@_N@std@@U?$_Select1st@U?$pair@$$CBW4EOpinionDeedType@@_N@std@@@3@U?$less@W` | `??0?$_Rb_tree_base@U?$pair@$$CBW4EOpinionDeedType@@_N@std@@V?$allocator@U?$pair@$$CBW4EOpinionDeedType@@_N@std@@@2@@std@@QAE@ABV?$allocator@` | 0x00451182 `?ListNode_AllocateNode_Variant_K@@YIPAPAXPAPAXPAX1@Z` | **no** |

## Copies that differ from their landed function at HEAD already

None in the rows of this kit.

## Landing
- Queue subject: `land: 18 rows are thin rows of files that already hold their function (C_THIN3_1)`
- Body: `Members of standard containers, ten deleting destructors and two inline destructors had files of their own with made-up names. They include the landed file that makes them now and take the names of the compiler and the PDBs. ~CBulletTimeManager, the function that deletes a CBulletTimeManager and ~CTCTrophy use their shared headers, and the constructor of CModeRockTrollVulnerable reads a string in the form of Fable.exe. No function changes a byte.`
