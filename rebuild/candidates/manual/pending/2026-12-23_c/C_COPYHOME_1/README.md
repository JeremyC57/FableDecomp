# C_COPYHOME_1: ten copies of functions that stand elsewhere, cured in the rows that hold them, 11 rows

Account C link-first kit, from the coordinator's list of copies that differ from their homes. No function changes: every row's own bytes are Fable.exe's before and after.

**On top: what needs reading**

- **0x00804020 no longer has the flag /d2inlT68** (CATALOG_EDITS.tsv). With it the function was right, but the copy of `__find_if` 0x00807C30 in the same object was not, and no change of the source cured that copy. Plain C++ was tried first: without any flag every called template but 0x00809A70 is right (that one takes one switch more, STLP_VECTOR_OVERFLOW_OUTOFLINE of stlport/fable_containers.h, which its own row has too: Fable.exe calls the vector's overflow function from it, 0x00809C42), and the function itself differs in two places only, where VC7.1 expands `vector::erase` and Fable.exe calls it (0x00804726, 0x00804798). /d2inlS with 20, 60, 100, 200 and /d2inlT with 50, 68, 80, 120 were tried next: only /d2inlT68 gives the function, and none gives the function and the copy together. So these two calls stand under a scoped `#pragma inline_depth(0)`, as the two calls of the copy constructor 0x00808470 did before; each pair has its `// Inline-budget: inline_depth(0)` line. A fifth call, of LowerBound 0x0040F020 at 0x00804373, uses the form that engine/CThing.h has for this function already.
- **0x009415B0 calls another constructor than HEAD's text says.** HEAD had a local filter class whose constructor takes a pointer to a thing. FableWin.pdb has two constructors for CMessageEventFilter_IsOriginatedByThing. The one that takes `const CThing &` stands in message_event_filters.cpp, line 74: it is strong, its home is 0x006AF2B0, and it is only declared here. The one that takes the id, `??0CMessageEventFilter_IsOriginatedByThing@@QAE@_K@Z`, stands in message_event_filters.hpp, line 75, and its only copy is in ai_state_group_kid_play_hopscotch.obj, the object of this very function: it is inline, and Fable.exe has it expanded at 0x0094163A. The row now calls that one, so its object holds no second definition of 0x006AF2B0. home_change.py has a line that calls 0x006AF2B0 inline because 0x009415B0 expands it; what is expanded there is the constructor with the id, so 0x006AF2B0 stays strong.
- **One shared header changes**, engine/CMessageEventFilters.h, inside a branch that no file at HEAD selects.

## 1. What changes

11 rows. 3 functions take another name; the others keep theirs and only call by better names. Shared headers: 1 edited, 0 new; see below.

**Own names.** The names are shortened (no `class`, no allocator); the exact spellings are in logs/C_COPYHOME_1.tsv.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x00414EF0 | `void CCombatWheel_ResetRings(RingVec *)` | `CArray<CCharString>::~CArray<CCharString>(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x006AE830 | `void CThingSearchToolsMethods::GetAllLeafThings<CThingAICreature, CResultList<CThingAIC...` | `void CThingSearchTools::GetAllLeafThings<CThingAICreature, std::list<CThingAICreature *>, CThingFilter_None>(CThingFilter_None const &, std::list<CThingAICreature *> &...` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00AB3550 | `void * C3DAnimationBuilder_CompositeScalarDeletingDestructor(void *, int, unsigned int)` | `void * C3DAnimationBuilder::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |

**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe (calls to the rows above not repeated):

| Target | Name | Rows |
|---|---|---|
| 0x0049C780 | `std::list<CClass *> const & CThingSearchTools::PeekTypeList(long) const` | 0x006AE830 |
| 0x006AF2B0 | `CMessageEventFilter_IsOriginatedByThing::CMessageEventFilter_IsOriginatedByThing(CThing const &)` | 0x0090CA60 |
| 0x008CD0D0 | `bool CDefClassBase::GetSubDef<CBalverineBattleDef>(CDefPointer<CBalverineBattleDef const> *) const` | 0x008CCD70 |
| 0x0090CA60 | `void CAIStateGroup_MinionGossip::OnReplace(void)` | 0x0090E590 |
| 0x0090DEE0 | `CMessageEvent const * CMessageEventManager::FindMostRecentMessage<CFilter_Bind2<CMessageEventFilter_IsOfType, CMessag...` | 0x0090CA60, 0x009415B0 |
| 0x0099A300 | `CBaseClassNonCopyable::~CBaseClassNonCopyable(void)` | 0x00AB3550 |

**Flags.** CompilerFlags of the catalog (CATALOG_EDITS.tsv): 0x00804020 /O2 /Oy /W3 /d2inlT68 -> /O2 /Oy /W3, 0x00AB3550 PASS_00ab3550 -> 00ab3550_TEST PASS, 0x00414EF0 CCombatWheel -> CArray<CCharString>, 0x00414EF0 CCombatWheel_00414ef0_TEST PASS -> 00414ef0_TEST PASS, 0x0090E590 BANDITGOSSIP_ONREPLACE_OK -> 0090e590_TEST PASS.

**Not a plain rename.** Ten copies in six landed files are wrong in a linked program: a stand-in under a name of its own is linked beside the real function and called in its place, and a pick-any copy with other bytes takes the place of the real one when its file comes first. The kit has 11 rows.

**Class tables, slots before and after.** The length was read in Fable.exe. "Wrong slots" are the ones whose function has no home under the name in the table, or another home than Fable.exe's.

| Table | Class | Slots in Fable.exe | Slots at HEAD | Wrong slots at HEAD | Slots now | Wrong slots now | Rows |
|---|---|---|---|---|---|---|---|
| 0x0129E9C8 | `C3DAnimationBuilder` | 1 | 1 | 1 | 1 | 0 | 0x00414EF0 0x00AB1660 0x00AB3550 |

**Renamed homes.** 3 homes change their name. All new names are in the PDBs.

| Row | Name before | Name now |
|---|---|---|
| 0x006AE830 | `??$GetAllLeafThings@VCThingAICreature@@U?$CResultList@PAVCThingAICreature@@@@VCThingFilter_None@@@CThingSearchToolsMethods@@QAEXABVCThingFilter_None@@AAU?$CResultList@PAVCThingAICreature@@@@@Z` | `??$GetAllLeafThings@VCThingAICreature@@V?$list@PAVCThingAICreature@@V?$allocator@PAVCThingAICreature@@@std@@@std@@VCThingFilter_None@@@CThingSearchTools@@QBEXABVCThingFilter_None@@AAV?$list@PAVCThingAICreature@@V?$allocator@PAVCThingAICreature@@@std@@@std@@@Z` |
| 0x00AB3550 | `?C3DAnimationBuilder_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GC3DAnimationBuilder@@UAEPAXI@Z` |
| 0x00414EF0 | `?CCombatWheel_ResetRings@@YIXPAURingVec@@@Z` | `??1?$CArray@VCCharString@@@@QAE@XZ` |

**Deleting destructors.** 1 home of slot 0 had a made-up name and a hand-written body. The compiler writes this function beside the class table, and the file of another row of the class, mostly the constructor's, emits it now byte for byte as in Fable.exe. So each of these rows is a thin row of that file, without code of its own: 0x00AB3550. The gate does not ask a HOME_CHANGE line for a deleting destructor.

**Local classes replaced by shared headers.** These rows wrote their own copies of classes that have a shared header, or that more than one row needs.

| Row | Local classes at HEAD that are gone | Local classes that stay |
|---|---|---|
| 0x00414EF0 | RingVec | none |
| 0x006AC140 | CThingFilter_None CThingList CThingSearchTools SThingNode | none |
| 0x006AE830 | CResultList CThing CThingAICreature CThingFilter_None CThingList CThingSearchToolsMethods SNode __true_type iterator | none |
| 0x008CCD70 | CBalverineBattleDef CCombatActionBase CCreatureActionBase CCreatureAction_BalverineCorneredJumpIntoSky CCreatureAction_BalverineDropInFromSky CCreaturePointer CDefBase CDefClassBase CDefPointer CModeIntangible CRightHandedSet CTCGraphicAppearance CTCParticleAttacher CTCPhysicsBase CTCWillResponse CThing CThingCreatureBase | none |
| 0x0090CA60 | CAIBrain CAIStateGroupBase CAIStateGroup_MinionGossip CFilter_Bind2 CMessageEventFilter_IsOfType CMessageEventFilter_IsOriginatedByThing CMessageEventManager CTCCreatureModeManager CTCGossip CWorld | none |
| 0x0090E590 | CAIStateGroup_BanditGossip CThingCreatureBase | none |
| 0x009415B0 | CAIBrain CAIStateGroupBase CAIStateGroupBaseW CAIStateGroup_KidPlayHopscotch CFilter_Bind2 CFilter_Bind3 CMessageEventFilter_HasExtraData CMessageEventFilter_IsForThing CMessageEventFilter_IsOfType CMessageEventFilter_IsOriginatedByThing CMessageEventManager CTCUserActionPointBase CWorld | none |
| 0x00AB1660 | C3DAnimationBuilder CBaseClassNonCopyable CCharString | none |

**The ten copies.** "Pick-any" is a copy that the compiler writes in every file that needs it and of which the linker keeps one; "own definition" is one that the linker keeps beside the real function.

| Row | Copy of | At HEAD | Now |
|---|---|---|---|
| 0x0041E6D3 | 0x0053FD00 `CAction::~CAction` | pick-any | gone: the destructor is only declared |
| 0x006AC140 | 0x006AE830 `GetAllLeafThings` for a list of AI creatures | own definition, a made-up class | pick-any, right |
| 0x00804020 | 0x00809A70 `GetAllThingsInRoughArea` | pick-any | pick-any, right |
| 0x00804020 | 0x00809D60 and 0x0080A850, two `remove_copy_if` | pick-any | pick-any, right |
| 0x00804020 | 0x00809F80 and 0x0080A910, two `__find_if` | pick-any | pick-any, right |
| 0x008CCD70 | 0x008CD0D0 `GetSubDef<CBalverineBattleDef>` | own definition, another signature | pick-any, right |
| 0x0090CA60 | 0x0090DEE0 `FindMostRecentMessage` | own definition, a made-up name | pick-any, right |
| 0x00AB1660 | 0x00AB3550 `C3DAnimationBuilder`, scalar deleting destructor | pick-any | pick-any, right |

**Three more copies in 0x00804020 are cured on the way**, 0x00807B70, 0x00807C30 and 0x00807F20, templates that this function calls. They were wrong at HEAD too, but were not on the list because their names hold a part that belongs to the file.

**The five rows that come along.** 0x009415B0 and 0x0090CA60 both call 0x0090DEE0, and both had it under the made-up name `FindMostRecentMessage_0090dee0`; that name is gone. 0x006AE830 is the home of the function that 0x006AC140 calls and had a name with a made-up class in it. 0x00AB3550 is the home of the destructor that 0x00AB1660 writes; the constructor's file produces it, so the row is now a file that includes that of 0x00AB1660. The fourth is 0x00414EF0, which that destructor calls; see below. The fifth is 0x0090E590, `CAIStateGroup_BanditGossip::OnReplace`: it calls 0x0090CA60, the function of its base class, and had it under the made-up name `BaseGroupOnReplace`; it now stands on the shared headers.

**One copy outside the kit is listed, not cured.** With its real name 0x00414EF0 meets the copy that the object of 0x00CE7670 holds at HEAD already. That copy is a jump to `~vector<CCharString>` 0x00414EA0, because Fable.exe calls 0x00414EA0 from 0x00CE7670 (0x00CE7AF1, 0x00CE7FF6) and the file therefore declares it only. Nothing uses the copy, the file of 0x00414EF0 stands before that of 0x00CE7670 in the link order, and an emulator run finds the same behaviour (DIFFCOPY_OK.txt, logs/control). A written destructor in CArray was tried in 0x00CE7670 and gives the same copy.

**The name of 0x006AE830.** FableWin.pdb has five functions `GetAllLeafThings` for CThingAICreature. Three stand in tc_inventory_map.obj and one in world_map.obj; these take a bound pair of filters, and the last a list of `const CThingPhysical *`. One, 01DFC1F0, takes the filter CThingFilter_None and a `std::list<CThingAICreature *>`; it stands in thing_player_creature.obj. The second PDB set has it as well. Fable.exe agrees in every part:

- The class: the function reads type list 1, which is CThingAICreature.
- The container: each entry is put into a node of 12 bytes at the end of a ring, which is a list.
- The filter: there is no call and no test between the check of the scan flag and the insertion, which is CThingFilter_None.
- The caller: the only one is 0x006AC140, `CThingPlayerCreature::ResetThingReactions`, in the file whose object holds 01DFC1F0; its loop writes +0xF4 of each entry, a member of CThingCreatureBase.

**0x0041E6D3 keeps its local classes.** This function handles the actions of the whole user interface, and its text still describes many classes by itself. The kit adds one line to it, the switch that leaves the destructor of CAction declared, and touches nothing else.

**Names that change inside the texts.** In 0x008CCD70 the two calls through the physics component are `SetAsPushableByHero` (slot 84) and `ResetPosition` (slot 31), and both new actions are CCreatureAction_BalverineDropInFromSky; the time is the member TimeInTrees of CBalverineBattleDef. In 0x0090CA60 the mode manager is asked for by its type, as HEAD had it, because the shorter form would write a copy of 0x005CC447 in other bytes than its row.

**Four calls whose target is landed under another spelling.** 0x00804020 calls 0x008059F0, 0x008065C0, 0x00807B70 and 0x0080A850, whose homes are written without the unnamed namespace that their classes stand in. The addresses and the bytes are the same, only the names differ, and HEAD's object has the same four names.

**0x00414EF0 gets its real name.** It was landed as `CCombatWheel_ResetRings`. Its only caller in Fable.exe is 0x00AB3556, in the destructor of C3DAnimationBuilder, whose first member is a `CArray<CCharString>`; it destroys strings of 4 bytes each and frees the block. Both PDBs have `CArray<CCharString>::~CArray` in command_line.obj. The constructor's file produces it, so this row too is now a file that includes that of 0x00AB1660. The two stand-in names for this address, `CCombatWheel_ResetRings` and `DestructMember_00414ef0`, go away.

**Tests.** Nine rows get a new test: 0x00414EF0, 0x006AC140, 0x006AE830, 0x008CCD70, 0x0090CA60, 0x0090E590, 0x009415B0, 0x00AB1660 and 0x00AB3550. Each links the object of its row and runs the function. 44 controls were run, each with one error in the function or in a shared header, and the tests failed on every one of them. The old test of 0x00AB3550 called nothing, and those of 0x00414EF0 and 0x0090E590 ran a copy written into the test; the pass lines in the catalog change with them. The tests of 0x0041E6D3 and 0x00804020 stay as they are.

**Comments.** The head comments of the nine rows with a new text are written anew.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse; better in 0x00AB1660.
- Slot names against the homes: all 13 slots of the 7 class tables in the objects of the kit were read; the function at each address of Fable.exe has the same name in the table and in its own row (0 others, 0 slots without a row).
- Used copies that differ from their home, the same as at HEAD (open work):
  - 0x0041E6D3: `??9_List_iterator_base@std@@QBE_NABU01@@Z` (home 0x0041C7C0, 18 bytes)
  - 0x0041E6D3: `??0CPixelFormat@@QAE@JJJJ@Z` (home 0x0041C850, 32 bytes)
  - 0x0041E6D3: `?ReleaseData@?$CCountedPointer@VCTexture@@@@QAEXXZ` (home 0x0041BB30, 44 bytes)
  - 0x0041E6D3: `?DeleteData@?$CCountedPointer@VCTexture@@@@SIXPAX@Z` (home 0x0041BD80, 21 bytes)
  - 0x0041E6D3: `?LowerBound@?$CVectorMap@W4ETCInterfaceType@@PAVCTCBase@@V?$CKeyPairCompareLess@W4ETCInterfaceType@@PAVCTCBase@@@@@@QAEPAU?$pair@W4ETCInterf` (home 0x0040F020, 61 bytes)
  - 0x0041E6D3: `?size@?$list@JV?$allocator@J@std@@@std@@QBEIXZ` (home 0x0042B677, 46 bytes)
  - 0x0041E6D3: `?size@?$list@PAVCActionParam@NUISystem@@V?$allocator@PAVCActionParam@NUISystem@@@std@@@std@@QBEIXZ` (home 0x0042B636, 46 bytes)
  - 0x0041E6D3: `??0?$CCountedPointer@VCTexture@@@@QAE@PAVCTexture@@@Z` (home 0x0041C030, 62 bytes)
  - 0x0041E6D3: `?size@?$list@PAVCList@NUISystem@@V?$allocator@PAVCList@NUISystem@@@std@@@std@@QBEIXZ` (home 0x0042B707, 46 bytes)
  - 0x0041E6D3: `??$_M_find@VCCharString@@@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@J@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@J@std@@@3@U?$les` (home 0x0042B467, 73 bytes)
  - 0x0041E6D3: `??$_M_insert_dispatch@U?$_List_iterator@PAVCComponent@NUISystem@@U?$_Const_traits@PAVCComponent@NUISystem@@@std@@@std@@@?$list@PAVCComponent` (home 0x0042B4C3, 76 bytes)
  - 0x0041E6D3: `??A?$map@KVCUIState@NUISystem@@U?$less@K@std@@V?$allocator@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@4@@std@@QAEAAVCUIState@NUISystem@@ABK@Z` (home 0x0042D5B1, 87 bytes)
  - 0x00804020: `?_M_insert_overflow@?$vector@VCTargetPoint@NPlayerTargeting@@V?$allocator@VCTargetPoint@NPlayerTargeting@@@std@@@std@@IAEXPAVCTargetPoint@NP` (home 0x008092D0, 257 bytes)
- Unused copies that differ from their home, the same as at HEAD: nothing in the object refers to them (open work):
  - `?_M_incr@_List_iterator_base@std@@QAEXXZ` (home 0x0041C7A0) in 0x0041E6D3
  - `?_M_decr@_List_iterator_base@std@@QAEXXZ` (home 0x0041C7B0) in 0x0041E6D3
  - `?HasTC@CThing@@QBE_NW4ETCInterfaceType@@@Z` (home 0x004118C0) in 0x0041E6D3
  - `??_GCTexture@@QAEPAXI@Z` (home 0x0041BB00) in 0x0041E6D3
  - `??R?$less@VCCharString@@@std@@QBE_NABVCCharString@@0@Z` (home 0x0042AAB3) in 0x0041E6D3
  - `??1?$CCountedPointer@VCTexture@@@@QAE@XZ` (home 0x0041BC90) in 0x0041E6D3
  - `??0C2DBoxI@@QAE@ABVC2DCoordI@@J@Z` (home 0x00434740) in 0x00804020
  - `??$PeekTC@$$CBVCTCCarrying@@@CThing@@QBE_NPAPBVCTCCarrying@@@Z` (home 0x0059422B) in 0x00804020

## 3. Open work

- Rows outside the kit that still call one of these functions by another name (target: rows): 0x0049C780: 0x005C0D9D, 0x006186F0, 0x00618790, 0x006698D0, 0x00685EE0, 0x007461C0; 0x008CD0D0: 0x008CC8E0, 0x00905550; 0x0099A300: 9 rows.
- The four homes 0x008059F0, 0x008065C0, 0x00807B70 and 0x0080A850 keep a spelling without the unnamed namespace; that is work for a later kit.
- 0x00905550 and 0x008CC8E0 hold local classes under the same names as the ones that go away here; they are not touched.
- The row 0x006AF290 is named as a constructor of CMessageEventFilter_IsOriginatedByThing that takes a pointer. FableWin.pdb has no such constructor; it has IsTargettedAtThing(const CThing &) in message_event_filters.cpp, line 63, in front of 0x006AF2B0 (line 74), and engine/CMessageEventFilters.h already names 0x006AF290 so. The next kit, C_ALIVESLOT_1, has that row.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 11.
- Behaviour tests (`logs/kit_tests.log`): 11 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 11 rows pass, 0 stop.
- Call targets (step 4c): C_COPYHOME_1: 1986 references, 0 BAD, 0 BAD VALUE, 13 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
- Row data (step 4d): C_COPYHOME_1: 11 rows read, 389 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 11 row objects, 0 clashes; 4 new self names, 27 identical pick-any copies elsewhere, 1 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 0; NONAME lines 2.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_COPYHOME_1 renamed homes 4 call sites 2 groups to look at 0
- Local classes (`local_models.py`): 11 sources, 0 new models, OK.
- Access letters against the PDBs (`access.py`): 1086 names, 0 wrong.
- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): **stopped at step 6b**, which lists the 1 unused outside copies (`logs/precheck.log`, last line; DIFFCOPY_OK.txt). Every other step passed on this build.
- **Selection change (step 7d).** 2 homes, 0x00414EF0, 0x00AB3550, go from strong to pick-any: 1 deleting destructor, 1 template function or member of a class template (0x00414EF0).
- Full gate, all steps, on this stage: GATES_PASS on c818960e5f (`logs/land_check.log`).

## Landing

- Queue subject: land: ten copies of functions that stand in rows of their own, wrong in six other files, now have the bytes of their homes (11 rows)
- Body: Six landed files each held a copy of a function that has a row of its own, ten copies in all, and each copy had other bytes than that row. Four were plain stand-ins under made-up names, which the linker keeps beside the real function; six were copies that the linker may take in place of it. The files now use the shared headers, and each copy has the bytes of the row at its address or is gone. Five rows come along: the callers and the home of two of the stand-ins, one more home, and a caller that had a made-up name for one of the rows. 0x00804020 loses its hidden compiler flag, 0x006AE830, 0x00AB3550 and 0x00414EF0 get their names from the PDB, and nine rows get a new test.
