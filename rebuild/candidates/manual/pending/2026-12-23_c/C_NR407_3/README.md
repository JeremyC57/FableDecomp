# C_NR407_3: erase functions of the shared tree templates and their calls of _Rebalance_for_erase, 45 rows

Account C link-first kit, from the combined order (names and wrong copies), lane 2. No function changes: every row's own bytes are Fable.exe's before and after.

**On top: what needs reading**

- **A landed name was wrong: 0x00783CC0 is `std::map<unsigned __int64, CIntelligentPointer<CThing> >::erase(iterator)`, not the erase of the tree.** The tree's erase is 0x00782F60. Both have the same 66 bytes. Two sources:
  - The compiler: 0x00783A30 `CTCBoastingCrowdControl::GetCrowd`, compiled with the body of the tree's erase visible (`FABLE_RETAIL_STLP_TREE_ERASE_BODY`), keeps its 393 bytes, writes the tree's erase first and the map's after it, and calls the map's. Fable.exe calls 0x00783CC0 there (at 0x00783ACC), and nothing calls 0x00782F60.
  - Landed pairs of the same kind in Fable.exe: 0x007921C0 (tree, not called) and 0x00792640 (map, called at 0x00790E37); 0x00797760 and 0x00797A60 (called at 0x007963D7); 0x00519560 and 0x0051A2F0 (called at 0x0050045B and 0x0050050B).
  - 0x00783A30 and 0x00783CC0 are in this kit for that reason. Before, 0x00783A30 held an unused copy of the map's erase with 17 bytes; its copies of both functions equal Fable.exe now.
- **0x006E6E50 is the map's erase and the landed 0x006E6DD0 the tree's,** by order only: a unit that erases from `map<long, CScriptConversation>` writes the tree's first and then the map's, as in the pairs above. Nothing in Fable.exe calls either of them, because the one user, RemoveConversation 0x006E5990, has the erase in place. So there is no call that proves it.
- **35 rows keep a test that only holds a copy of the function** (they are listed in MODEL_TESTS.tsv). Such a test is no evidence for the row. In these rows nothing changes but one name: the object differs from HEAD's object only in the name of the function it calls.
- **The texts are the prepared ones of ord/ready, with these changes of mine:** 0x006E6E50, 0x00782F60, 0x00783CC0, 0x008131B0, 0x00883230 and 0x006F4E40 are explicit instantiations of the shared std::map and _Rb_tree now, on stlport/fable_map.h; 0x00694020 uses std::vector and calls the shared algorithms (for_each, __find_if, remove_copy_if, __copy, __destroy_aux) by their names (the five open points of 0x00694020 in C_NR407_4 are done with it). 0x0042ADB6 has a whole Leaf line.
- **0x006962C0 comes from C_NR407_4,** because 0x00694020 calls it by its new name. It is `std::__copy` of the shared STLport header for `CCountedPointer<NCreatureAction::CActionEventBase>`, an explicit instantiation as in the landed 0x00764BC0. FrameUpdate calls it at 0x006940BE for its vector ActionEvents, and that gives the class of the elements. The two other calls in Fable.exe, at 0x0069664C and 0x00696CC8, stand in functions that have no rows. Its tables change with it: the module is `std` now, the name `std::__copy`.
- **0x00694020 defines two small classes that have no shared header,** NCreatureAction::CIsActionEventFinished (an empty predicate, in all three PDBs) and NCreatureAction::CDispatchActionEventIfActivationFrame. Their operator() takes a reference that is not const, and the constructor of the second takes the action by reference, as FableWin.pdb and Ego_d.pdb have it; the prepared text had a const reference and a pointer. The three landed functions that take these predicates, 0x00695B20, 0x00695E30 and 0x00696240, still declare it const: they are not in this kit and go into a later one. The functions' own names do not hold that type, so the calls bind all the same.
- **Local classes with a shared header, all in 0x00694020** (one try each with the switches the header has):

  | class | result |
  |---|---|
  | CMainGameComponent, CTCEntityEvents, CSoundPair, CSoundInit, CTCSoundPlayer | the shared header is used now; the object keeps the same code and names |
  | CThing (with its own CVectorMap specialisation) | stays: with engine/CThing.h the function has 960 bytes, not 1032 |
  | CCreatureActionBase | stays: engine/CCreatureActionBase.h does not declare UpdateActionMovement (0x00692AA0); it needs a new switch. Five virtual functions of the local class have helper names (SetProgress, Finish, GetAnimationLength, UpdateAnimation, GetSpeedScale), as at HEAD |

- **One copy in 0x00694020 differs from its home and is not used:** CTCHaste::SetActionSpeedMultiplier (home 0x005812AE, first difference at byte 0, 54 bytes) is expanded in the function; the copy the compiler writes besides is the same as at HEAD and no code calls it.
- **Eight names stand in no PDB** and have a line in descriptive_names.tsv: 0x0042ADB6, 0x006F4E40, 0x006962C0 and 0x00783CC0 are bound under this name by their callers (0x0042B854, 0x006F50B0, and in this kit 0x00694020 and 0x00783A30); 0x00782F60 and 0x006E6E50 are explained above; the other two are names by best evidence (the element class of the tree comes from the callers and from the members of the class that holds it): 0x008131B0 the tree of `CGroupMemberData`, 0x00883230 the tree of `CThingGraphicByPassFlagState`.
- **The count of names shown as proven falls by one, for 0x00783CC0** (agree_std becomes agree_descriptive, EXPECTED_ADD.tsv): at HEAD the row counted as proven under the wrong name of the tree; the right name, the erase of the map, stands in no PDB and has a descriptive line now.
- **Ten rows of the order's list are not here:** 0x0045DEBA 0x0056A980 0x0057926B 0x00579300 0x005B1D09 0x005B1D71 0x005BACBD 0x00783240 0x0079E580 0x009F0E30 stand in C_NR407_2 as well and go with that kit. No row of the list had nothing to do.

## 1. What changes

45 rows. 8 functions take another name; the others keep theirs and only call by better names. No shared header is edited.

**Own names.** The names are shortened (no `class`, no allocator); the exact spellings are in logs/C_NR407_3.tsv.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x0042ADB6 | `void MapEraseState::BinarySearchTree_EraseNode(unsigned long)` | `void std::_Rb_tree<NUISystem::CComponent *, std::pair<NUISystem::CComponent *const, NUISystem::CComponent *>, std::_Select1st<std::pair<NUISystem::CComponent *const, N...` | descriptive: one-source:caller-binding |
| 0x006962C0 | `CCountedPointer * Move_CountedPointer_006962c0(CCountedPointer *, CCountedPointer *, CC...` | `CCountedPointer<NCreatureAction::CActionEventBase> * std::__copy<CCountedPointer<NCreatureAction::CActionEventBase> *, CCountedPointer<NCreatureAction::CActionEventBas...` | descriptive: one-source:caller-binding |
| 0x006E6E50 | `unsigned long CRetailTree_006e6e50::Erase_CRetailTree_006e6e50(CRetailTree_006e6e50::SN...` | `void std::map<long, CScriptConversation, std::less<long>>::erase(std::_Rb_tree_iterator<std::pair<long const, CScriptConversation>, std::_Nonconst_traits<std::pair<lon...` | descriptive: best-evidence:twin |
| 0x006F4E40 | `void CCombatantMap::DestroyNodeAndCleanup(SNode *, SNode *)` | `void std::_Rb_tree<unsigned __int64, std::pair<unsigned __int64 const, CCombatantInfo>, std::_Select1st<std::pair<unsigned __int64 const, CCombatantInfo>>, std::less<u...` | descriptive: one-source:caller-binding |
| 0x00782F60 | `unsigned long CRetailTree_00782f60::Erase_CRetailTree_00782f60(CRetailTree_00782f60::SN...` | `void std::_Rb_tree<unsigned __int64, std::pair<unsigned __int64 const, CIntelligentPointer<CThing>>, std::_Select1st<std::pair<unsigned __int64 const, CIntelligentPoin...` | descriptive: best-evidence:twin |
| 0x00783CC0 | `void std::_Rb_tree<unsigned __int64, std::pair<unsigned __int64 const, CIntelligentPoin...` | `void std::map<unsigned __int64, CIntelligentPointer<CThing>, std::less<unsigned __int64>>::erase(std::_Rb_tree_iterator<std::pair<unsigned __int64 const, CIntelligentP...` | descriptive: one-source:caller-binding |
| 0x008131B0 | `unsigned long CRetailTree_008131b0::Erase_CRetailTree_008131b0(CRetailTree_008131b0::SN...` | `void std::_Rb_tree<unsigned __int64, std::pair<unsigned __int64 const, CGroupMemberData>, std::_Select1st<std::pair<unsigned __int64 const, CGroupMemberData>>, std::le...` | descriptive: best-evidence:place |
| 0x00883230 | `unsigned long CRetailTree_00883230::Erase_CRetailTree_00883230(CRetailTree_00883230::SN...` | `void std::_Rb_tree<CThing *, std::pair<CThing *const, NScreenEffect::CScreenEffectPriorityStack::CScreenFilterEntry::CThingGraphicByPassFlagState>, std::_Select1st<std...` | descriptive: best-evidence:place |

**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe (calls to the rows above not repeated):

| Target | Name | Rows |
|---|---|---|
| 0x0042A34E | `std::_Rb_tree_node_base * std::_Rb_global<bool>::_Rebalance_for_erase(std::_Rb_tree_node_base *, std::_Rb_tree_node_b...` | 42 rows |
| 0x004AE0E0 | `CScriptConversation::~CScriptConversation(void)` | 0x006E6E50 |
| 0x00695B20 | `NCreatureAction::CDispatchActionEventIfActivationFrame std::for_each<CCountedPointer<NCreatureAction::CActionEventBas...` | 0x00694020 |
| 0x00695E30 | `CCountedPointer<NCreatureAction::CActionEventBase> * std::__find_if<CCountedPointer<NCreatureAction::CActionEventBase...` | 0x00694020 |
| 0x00696240 | `CCountedPointer<NCreatureAction::CActionEventBase> * std::remove_copy_if<CCountedPointer<NCreatureAction::CActionEven...` | 0x00694020 |
| 0x00696790 | `void std::__destroy_aux<CCountedPointer<NCreatureAction::CActionEventBase> *>(CCountedPointer<NCreatureAction::CActio...` | 0x00694020 |
| 0x006F4C20 | `void std::_Rb_tree<unsigned __int64, std::pair<unsigned __int64 const, CCombatantInfo>, std::_Select1st<std::pair<uns...` | 0x006F4E40 |
| 0x00A01C10 | `CBaseIntelligentPointer::~CBaseIntelligentPointer(void)` | 0x00782F60, 0x008131B0, 0x00883230 |

**Flags.** CompilerFlags of the catalog (CATALOG_EDITS.tsv): 0x006962C0 _global -> std, 0x00783CC0 std::_Rb_tree -> std::map<unsigned __int64, CIntelligentPointer<CThing>>.

**Not a plain rename.** The erase functions called the shared rebalance function under helper names, and six of them had tree classes of their own. 0x00783CC0 had the name of the tree function that stands at 0x00782F60. The copy loop at 0x006962C0 had a made-up name (`Move_CountedPointer_006962c0`) and classes of its own. The kit has 45 rows.

**Class tables, slots before and after.** The length was read in Fable.exe. "Wrong slots" are the ones whose function has no home under the name in the table, or another home than Fable.exe's.

| Table | Class | Slots in Fable.exe | Slots at HEAD | Wrong slots at HEAD | Slots now | Wrong slots now | Rows |
|---|---|---|---|---|---|---|---|

**Renamed homes.** 8 homes change their name. 0 of the new names are in the PDBs. Not in this spelling in a PDB: 0x0042ADB6 0x006962C0 0x006E6E50 0x006F4E40 0x00782F60 0x00783CC0 0x008131B0 0x00883230; the reason is given below.

| Row | Name before | Name now |
|---|---|---|
| 0x006E6E50 | `?Erase_CRetailTree_006e6e50@CRetailTree_006e6e50@@QAEKPAUSNode@1@@Z` | `?erase@?$map@JVCScriptConversation@@U?$less@J@std@@V?$allocator@U?$pair@$$CBJVCScriptConversation@@@std@@@3@@std@@QAEXU?$_Rb_tree_iterator@U?$pair@$$CBJVCScriptConversation@@@std@@U?$_Nonconst_traits@U?$pair@$$CBJVCScriptConversation@@@std@@@2@@2@@Z` |
| 0x00782F60 | `?Erase_CRetailTree_00782f60@CRetailTree_00782f60@@QAEKPAUSNode@1@@Z` | `?erase@?$_Rb_tree@_KU?$pair@$$CB_KV?$CIntelligentPointer@VCThing@@@@@std@@U?$_Select1st@U?$pair@$$CB_KV?$CIntelligentPointer@VCThing@@@@@std@@@2@U?$less@_K@2@V?$allocator@U?$pair@$$CB_KV?$CIntelligentPointer@VCThing@@@@@std@@@2@@std@@QAEXU?$_Rb_tree_iterator@U?$pair@$$CB_KV?$CIntelligentPointer@VCThing@@@@@std@@U?$_Nonconst_traits@U?$pair@$$CB_KV?$CIntelligentPointer@VCThing@@@@@std@@@2@@2@@Z` |
| 0x006962C0 | `?Move_CountedPointer_006962c0@@YIPAUCCountedPointer@@PAU1@00USIteratorTag@@1@Z` | `??$__copy@PAV?$CCountedPointer@VCActionEventBase@NCreatureAction@@@@PAV1@H@std@@YIPAV?$CCountedPointer@VCActionEventBase@NCreatureAction@@@@PAV1@00ABUrandom_access_iterator_tag@0@PAH@Z` |
| 0x00783CC0 | `?erase@?$_Rb_tree@_KU?$pair@$$CB_KV?$CIntelligentPointer@VCThing@@@@@std@@U?$_Select1st@U?$pair@$$CB_KV?$CIntelligentPointer@VCThing@@@@@std@@@2@U?$less@_K@2@V?$allocator@U?$pair@$$CB_KV?$CIntelligentPointer@VCThing@@@@@std@@@2@@std@@QAEXU?$_Rb_tree_iterator@U?$pair@$$CB_KV?$CIntelligentPointer@VCThing@@@@@std@@U?$_Nonconst_traits@U?$pair@$$CB_KV?$CIntelligentPointer@VCThing@@@@@std@@@2@@2@@Z` | `?erase@?$map@_KV?$CIntelligentPointer@VCThing@@@@U?$less@_K@std@@V?$allocator@U?$pair@$$CB_KV?$CIntelligentPointer@VCThing@@@@@std@@@3@@std@@QAEXU?$_Rb_tree_iterator@U?$pair@$$CB_KV?$CIntelligentPointer@VCThing@@@@@std@@U?$_Nonconst_traits@U?$pair@$$CB_KV?$CIntelligentPointer@VCThing@@@@@std@@@2@@2@@Z` |
| 0x0042ADB6 | `?BinarySearchTree_EraseNode@MapEraseState@@QAEXK@Z` | `?erase@?$_Rb_tree@PAVCComponent@NUISystem@@U?$pair@QAVCComponent@NUISystem@@PAV12@@std@@U?$_Select1st@U?$pair@QAVCComponent@NUISystem@@PAV12@@std@@@4@U?$less@PAVCComponent@NUISystem@@@4@V?$allocator@U?$pair@QAVCComponent@NUISystem@@PAV12@@std@@@4@@std@@QAEXU?$_Rb_tree_iterator@U?$pair@QAVCComponent@NUISystem@@PAV12@@std@@U?$_Nonconst_traits@U?$pair@QAVCComponent@NUISystem@@PAV12@@std@@@2@@2@@Z` |
| 0x006F4E40 | `?DestroyNodeAndCleanup@CCombatantMap@@QAEXPAUSNode@@0@Z` | `?erase@?$_Rb_tree@_KU?$pair@$$CB_KUCCombatantInfo@@@std@@U?$_Select1st@U?$pair@$$CB_KUCCombatantInfo@@@std@@@2@U?$less@_K@2@V?$allocator@U?$pair@$$CB_KUCCombatantInfo@@@std@@@2@@std@@QAEXU?$_Rb_tree_iterator@U?$pair@$$CB_KUCCombatantInfo@@@std@@U?$_Nonconst_traits@U?$pair@$$CB_KUCCombatantInfo@@@std@@@2@@2@0@Z` |
| 0x008131B0 | `?Erase_CRetailTree_008131b0@CRetailTree_008131b0@@QAEKPAUSNode@1@@Z` | `?erase@?$_Rb_tree@_KU?$pair@$$CB_KVCGroupMemberData@@@std@@U?$_Select1st@U?$pair@$$CB_KVCGroupMemberData@@@std@@@2@U?$less@_K@2@V?$allocator@U?$pair@$$CB_KVCGroupMemberData@@@std@@@2@@std@@QAEXU?$_Rb_tree_iterator@U?$pair@$$CB_KVCGroupMemberData@@@std@@U?$_Nonconst_traits@U?$pair@$$CB_KVCGroupMemberData@@@std@@@2@@2@@Z` |
| 0x00883230 | `?Erase_CRetailTree_00883230@CRetailTree_00883230@@QAEKPAUSNode@1@@Z` | `?erase@?$_Rb_tree@PAVCThing@@U?$pair@QAVCThing@@VCThingGraphicByPassFlagState@CScreenFilterEntry@CScreenEffectPriorityStack@NScreenEffect@@@std@@U?$_Select1st@U?$pair@QAVCThing@@VCThingGraphicByPassFlagState@CScreenFilterEntry@CScreenEffectPriorityStack@NScreenEffect@@@std@@@3@U?$less@PAVCThing@@@3@V?$allocator@U?$pair@QAVCThing@@VCThingGraphicByPassFlagState@CScreenFilterEntry@CScreenEffectPriorityStack@NScreenEffect@@@std@@@3@@std@@QAEXU?$_Rb_tree_iterator@U?$pair@QAVCThing@@VCThingGraphicByPassFlagState@CScreenFilterEntry@CScreenEffectPriorityStack@NScreenEffect@@@std@@U?$_Nonconst_traits@U?$pair@QAVCThing@@VCThingGraphicByPassFlagState@CScreenFilterEntry@CScreenEffectPriorityStack@NScreenEffect@@@std@@@2@@2@@Z` |

**Local classes replaced by shared headers.** These rows wrote their own copies of classes that have a shared header, or that more than one row needs.

| Row | Local classes at HEAD that are gone | Local classes that stay |
|---|---|---|
| 0x0042ADB6 | MapEraseState | none |
| 0x00694020 | CActionEventPointer CActionEventVector CIsActionEventDone CMainGameComponent CSoundInit CSoundPair CTCEntityEvents CTCSoundPlayer SRandomTag | CCreatureActionBase CDispatchActionEventIfActivationFrame CThing SCutSceneNode SCutSceneTree |
| 0x006962C0 | CCountedPointer SCountBlock SIteratorTag | none |
| 0x006E6E50 | CRetailTree_006e6e50 CValue_004ae0e0 SNode | none |
| 0x006F4E40 | CAttackingCombatantInfo CCombatantInfo CCombatantMap CDefendingCombatantInfo CRetailAllocator CSequenceVector SCombatantNode SCombatantValue SNode __false_type | none |
| 0x00782F60 | CRetailTree_00782f60 CValue_00a01c10 SNode | none |
| 0x00783CC0 | _Identity _Nonconst_traits _Rb_global _Rb_tree _Rb_tree_base_iterator _Rb_tree_iterator _Rb_tree_node _Rb_tree_node_base _STLP_alloc_proxy _Select1st allocator less pair | none |
| 0x008131B0 | CRetailTree_008131b0 CValue_00a01c10 SNode | none |
| 0x00883230 | CRetailTree_00883230 CValue_00a01c10 SNode | none |

**Tests.** The nine rows with a new class or body and 0x00783A30 (0x0042ADB6 0x00694020 0x006962C0 0x006E6E50 0x006F4E40 0x00782F60 0x00783A30 0x00783CC0 0x008131B0 0x00883230) have new tests. Each declares the function only and links the object of the row; without that object it does not link. The old tests of these rows held a copy of the function. Each new test was run again with one error at a time in the row or in the shared template it instantiates: 117 errors, 117 found. The tests of the other 35 rows do not change; they hold a copy (MODEL_TESTS.tsv). Against Fable.exe itself, on the built objects: `EXE C_NR407_3 rows 45 equal to Fable.exe 45 other bytes 0 other target 0` (exe.py: all bytes and the target of every relocation), `RETAIL rows 45 EQUAL 45` (retail.sh: exception tables, strings and unwind blocks too).

**Comments.** The head comments of the 35 name-only rows spoke of a helper; they name std::_Rb_global<bool>::_Rebalance_for_erase now and say what it gets. The head comment of 0x006F4E40 gives the right length, 237 bytes.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Descriptive names: 8, each with its basis in DESCRIPTIVE.tsv.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse.
- Slot names against the homes: all 11 slots of the 3 class tables in the objects of the kit were read; the function at each address of Fable.exe has the same name in the table and in its own row (0 others, 0 slots without a row).
- No used copy in the kit's objects differs from its home.
- Unused copies that differ from their home, the same as at HEAD: nothing in the object refers to them (open work):
  - `?SetActionSpeedMultiplier@CTCHaste@@QAEXPAXM@Z` (home 0x005812AE) in 0x00694020

## 3. Open work

- Rows outside the kit that still call one of these functions by another name (target: rows): 0x0042A34E: 11 rows; 0x004AE0E0: 0x004AE300, 0x004AE490; 0x00A01C10: 10 rows.
- The 35 rows keep their own node and tree classes; only the call has its real name.
- Their tests hold a copy of the function (MODEL_TESTS.tsv).
- 0x006962C0 is also called at 0x0069664C and 0x00696CC8, in functions without a row (behind 0x006965D0 and 0x00696B70); no landed text names those calls.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 45.
- Behaviour tests (`logs/kit_tests.log`): 45 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 45 rows pass, 0 stop.
- Call targets (step 4c): C_NR407_3: 151 references, 0 BAD, 0 BAD VALUE, 0 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
- Row data (step 4d): C_NR407_3: 45 rows read, 6 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 45 row objects, 0 clashes; 9 new self names, 7 identical pick-any copies elsewhere, 0 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 0; NONAME lines 0.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_NR407_3 renamed homes 9 call sites 11 groups to look at 1
- Local classes (`local_models.py`): 45 sources, 1 new models, OK.
- Access letters against the PDBs (`access.py`): 269 names, 0 wrong.
- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): passed on this build (`logs/precheck.log`, last line).
- **Selection change (step 7d).** 7 homes, 0x0042ADB6, 0x006962C0, 0x006E6E50, 0x006F4E40, 0x00782F60, 0x008131B0, 0x00883230, go from strong to pick-any: 7 template functions and members of class templates (0x0042ADB6, 0x006962C0, 0x006E6E50, 0x006F4E40, 0x00782F60, 0x008131B0, 0x00883230).
- Full gate, all steps, on this stage: GATES_PASS on 2118395ee2 (`logs/land_check.log`).

## Landing

- Queue subject: land: 35 rows of the tree containers call _Rebalance_for_erase by its real name, and ten more use the shared STLport templates (45 rows)
- Body: Work of the combined order (names and wrong copies). 35 erase functions declared the function 0x0042A34E under a helper name; they call std::_Rb_global<bool>::_Rebalance_for_erase of stlport/fable_map.h now. Nine more rows stand on the shared STLport templates now: seven are erase functions of std::map and _Rb_tree with their key and element class, one is CCreatureActionBase::FrameUpdate, and one is the std::__copy of its action events, which it calls. The tenth, CTCBoastingCrowdControl::GetCrowd, only sees the body of the erase function. One landed name was wrong: 0x00783CC0 is the erase of the map, not of its tree. No function changes its bytes. The ten rows have new tests that link the object of the row.
