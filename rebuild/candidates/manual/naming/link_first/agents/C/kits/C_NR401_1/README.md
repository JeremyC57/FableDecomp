# C_NR401_1: 35 rows under the names of their real types (camera tags, music entries, containment volumes, carry slots)

Account C link-first kit, 35 rows, one declaration in one shared header, no inline control. Drafts of the combined order (lane 1, place 15); hand work, tests and build by CB1.

**On top.**

- **One name of a landed row was wrong, and one row joins the kit for it.** 0x009431E0 was `CAIStateGroup_UsesSeat::GetRandomFreeSeatInBuilding`, the name of its byte twin 0x00938BF0. It calls `std::for_each` with `CAddOccupiedSeatToList` (0x00943990), the twin calls the one with `CAddFreeSeatToList` (0x00938E90). It is `CAIStateGroup_WorkAtSchool::GetRandomOccupiedSeatInBuilding(CThingBuilding&) const`, protected, in all three PDBs. All its calls are in 0x009432C0 (`CAIStateGroup_WorkAtSchool::Update`: 0x0094354F, 0x00943574, 0x009435EC, 0x009436AE), so that row is here too, with the new name.
- **One row keeps the state groups in the row:** 0x009432C0 writes `CAIStateGroupBase` and `CAIStateGroup_WorkAtSchool` itself, as at HEAD. Open work. 0x009431E0 stands on the shared headers of both.
- **One shared header changes:** engine/CAIStateGroup_WorkAtSchool.h gets the declaration of `GetRandomOccupiedSeatInBuilding` behind FABLE_RETAIL_CAISTATEGROUP_WORKATSCHOOL_GETRANDOMOCCUPIEDSEAT_DECL, off by default, no layout change. Only 0x009431E0 sets the switch. The 16 landed rows that read the header have the same text as before.
- **25 rows of the order's list are not in the kit.** For 18 there is nothing left to do (read/SAME.tsv). For 7 (0x005D9830 0x005D9870 0x005D98B0 0x005D98F0 0x005D9930 0x005D9970 0x005D99D0) the only change was a comment, and its new sentence was wrong.
- **One model test stays:** 0x009432C0 keeps the test of HEAD, which checks the rule of the school hours and does not call the row.
- **One unused copy that differs, as at HEAD:** in 0x00810C20 the copy constructor of `pair<CIntelligentPointer<CThing>, long>` (47 bytes, home 0x00788D88). Nothing refers to it. The copies of `CIntelligentPointer<CThing>::GetPItem` that 0x00810C20, 0x006A11F0 and 0x006A2D40 had at HEAD are gone. No new one.
- **One unused copy has no home after this kit:** 0x006BED50 writes a 5-byte copy of `std::iter_swap` for `pair<long, CMusicManager::CRegisteredMusicEntry>`, as at HEAD; the partition expands it and nothing refers to it. HEAD called 0x006BE870 iter_swap; that function is `std::swap`, so no address has the name iter_swap for this pair any more.
- **One unused copy outside the kit differs, as at HEAD:** 0x00A12EE0 (`CPhysicsMeshObject::GetNavigationLevelVolumes`) writes a copy of `CVectorMap<long, CCountedPointer<CContainmentVolume>>::Sort` of 99 bytes; the home 0x00827830 has 25. Nothing refers to the copy: Fable.exe expands Sort there, and so does the row. It is seen now because 0x00827830 gets this name.
- **18 descriptive names:** instances of STLport templates, which no PDB name list holds. Each is spelt as a landed caller or callee with the same element type binds it; DESCRIPTIVE.tsv gives the address of the call.
- No scaffolding helper. Unwind rows of renamed parents: 0.

## What was wrong

The rows had names without types (`_Push_heap`, `__adjust_heap`, `InsertionSort_004d1530`) or classes made up for one row (`CForwarder_00655e40`, `CVectorMap_T_00827830`, `CRetailTree_erase008834f0`, `FableHeap_00825b80`). Callers that use the shared templates found no home for these functions, and the rows called others by made-up names.

## What to read

- **Sort functions of `CVectorMap<float, CSubtitledMessage::CCameraTag>`:** 0x004CFD40 0x004CFEB0 0x004D0460 0x004D0660 0x004D0B50 0x004D1000 0x004D1530 0x004D2330. Each is one explicit instance of the shared STLport template.
- **The same for `CVectorMap<long, CCountedPointer<CContainmentVolume>>`:** 0x00825270 0x00825B80 0x00827350, and its `Sort` 0x00827830 (FableWin.pdb and Ego_d.pdb).
- **`std::swap` and `__unguarded_partition`:** 0x006A2D40 and 0x006A3440 for the carry slots, 0x006BE870 and 0x006BED50 for `CMusicManager::CRegisteredMusicEntry`. The two swaps were called iter_swap; iter_swap is expanded in the partition and calls swap. These four rows are compiled with /Gr, which is new for them in the catalog: Fable.exe passes the arguments of swap in ecx and edx (calls 0x006A3476 and 0x006BED86).
- **`CTCCarrying`:** 0x006A11B0 `HasCarrySlot`, 0x006A11F0 `GetThingInCarrySlot`, 0x006A1230 `IsCarrySlotFree`. The last two stand on engine/CTCCarrying.h and engine/CVectorMap.h now. HasCarrySlot uses engine/CVectorMap.h, but keeps its model of CTCCarrying, because that header does not declare it.
- **Forwarders with their names:** 0x00655E40 `std::__copy_backward_ptrs` and 0x00788FE6 `std::__copy_ptrs`. Both go to the general copy with a tag and a null distance pointer.
- **0x00810C20** `list<pair<CIntelligentPointer<CThing>, long>>::insert`, and **0x00884660** `map<CThing*, CThingGraphicByPassFlagState>::~map`. The prepared text called it `~_Rb_tree`, the name that 0x008842D0 with the same body has already. `~map` is in FableWin.pdb (one PDB, Screen_Effect_Priority_Stack.obj); the container constructor 0x00884620 stands directly before it, and the set of the same unit has the same order: tree 0x00883D60, set 0x00884220.
- **0x006E7FD0** `CDefendingCombatantInfo::CProng::GetProngVector` (was GetRotatedPosition) and **0x004C74B0** `CThing::DrawGetEditDrawInfo`: the names of the PDBs.
- **Calls only:** 0x00417001 0x0049E080 0x0049EBF0 0x004A2E90 call `CThing::SetCurrentThingManager` 0x004C74F0 by its name; 0x006A4CF0 calls `CThing::OnDie`; 0x004E4045, 0x0080D750 and 0x00946380 use the real vector, list iterator and find_if names.

## Tests

- At HEAD all tests of these rows were models that passed without the row's object. 34 rows get a new test. 33 of them link the row's object. 0x0080D750 takes in the source of the row, because the predicate of its remove_if stands in the unnamed namespace of that file.
- The sort functions are compared with the result of a plain sort or with the steps of the algorithm; elements with a counted or a watching pointer are checked by their counts, and the last use of an object deletes it once.
- **Control.** 457 objects with one error each in the function of the row: the tests failed on 424. 0x006A4CF0 is one jump and has no such object. In 0x0080D750 12 of 12 changed sources fail.
- The 33 that pass: a compare that differs only for a not-a-number (12), a division constant or its sign shift with the same result for these counts (6), a flag or result of 5 instead of 1 where only true or false counts (4), an unused tag argument (2), a larger frame or node (2), writes to a head that is freed right after them and its null test in 0x00884660 (5), and the null test before `free` in 0x009431E0 (2).

## Proof

- **Bytes.** All 35 rows equal Fable.exe over their whole length, and every call and data reference goes to the address it has in Fable.exe.
- **Tables.** 5 objects of the kit hold class tables. Every slot and every length agrees with Fable.exe (vtgate2.py, vtown.py), and slot 0 of each table was read apart (slot0.py).
- **Copies that the rows use.** usedcopies.py: 0 used copies differ from their home; the unused ones are named on top.
- **Copies outside the kit (step 6b).** 873 objects read, 0 clashes. 8 landed objects outside the kit hold a copy of a name that the kit gives: 7 are equal to the home, and one differs as at HEAD, 0x00A12EE0 (named on top).
- **Selection change (step 7d).** 14 homes, 0x004CFD40, 0x004CFEB0, 0x004D0460, 0x004D0660, 0x004D0B50, 0x004D1000, 0x004D1530, 0x00655E40, 0x006A2D40, 0x006A3440, 0x00788FE6, 0x00827350, 0x00827830, 0x00884660, go from strong to pick-any. 14 are members of class templates (0x004CFD40 0x004CFEB0 0x004D0460 0x004D0660 0x004D0B50 0x004D1000 0x004D1530 0x00655E40 0x006A2D40 0x006A3440 0x00788FE6 0x00827350 0x00827830 0x00884660): the language rule makes them pick-any. No other home changes.
- **Step 7b (owner link).** No unresolved name and no double definition is gained.
- **Tests.** 35 rows have a test and pass it with the text of the kit (kit_tests.log).
- **Call targets (step 4c).** 201 references read, 0 to a wrong address or value.
- **Things (ROWDATA).** 35 rows read, 10 constants, strings and tables compared, 0 differ.
- **Local models.** 3 new (local_models.py): `CEditEngineDrawInfo` in 0x004C74B0, `CIsFreeCookingPot` in 0x00946380, `CAddOccupiedSeatToList` in 0x009431E0. All three names are in FableWin.pdb; none has a shared header. Classes that a row writes although a shared header has them: 66 at HEAD, 26 with the kit, all listed below.

**Names closed.** EXPECTED_MOVES.tsv has 39 addresses that got a name: 17 end as agree_descriptive, 13 end as agree_std, 9 end as agree_pdb.

**NONAME lines** (calls to a name without a home, in the objects of the rows): none.

**LEFT.tsv.** No line: the build proved all 35 rows that have a HEAD object.

**Not checked.** The game was not run.

**Gate.** The full gate passed on FullDecomp-C 5c9aae84c1; stage sha fca500a83a61aecfef79e2e37aa01040858a1790.

## Landing

- Queue subject: land: sort and copy functions of four containers, three functions of CTCCarrying and the school seat search under their own names
- Body: 35 rows. The STLport functions that sort camera tags, music entries and containment volumes are instances of the shared templates now, under the names that their callers use. 0x009431E0 had the name of its byte twin; it is CAIStateGroup_WorkAtSchool::GetRandomOccupiedSeatInBuilding, and its caller 0x009432C0 uses that name. 34 rows get a new test that runs the code of the row.
- For A: the binding line of `GetRandomFreeSeatInBuilding` for 0x009431E0 has no user after this kit; 0x00938BF0 keeps the name.

## Local classes that stay

Each class was tried with the shared header, where one exists with the switches it already has. The header stayed where the row was still EQUAL, its test passed and no copy got worse. The rest is in this table; the check before the build lets exactly these pairs through. All of them stand in the same row at HEAD.

| row | class | why it stays |
|---|---|---|
| 0x00417001 | CBulletTimeManager | does not compile: the inline IsBulletTimeActive of the header uses map::empty, which the shared std::map does not have |
| 0x00417001 | CMainGameComponent | the header does not declare Render() without the editor switch |
| 0x00417001 | CNetworkClient | the header does not declare IsFreeToRender |
| 0x00417001 | CSystemManager | does not compile here: the header needs the Windows type HWND |
| 0x00417001 | CWorld | the header does not give PBulletTimeManager under the name the row reads |
| 0x0049E080 | CCamera | RHSet is private in the header and the row reads it |
| 0x0049E080 | CThingManager | does not compile: AddNewThingType in the header calls CClassFactory::AddNewClassType, which the class does not show here |
| 0x0049E080 | CWorld | the header does not declare GetCurrentSoundCamera |
| 0x0049EBF0 | CThingManager | does not compile: AddNewThingType in the header calls CClassFactory::AddNewClassType, which the class does not show here |
| 0x004A2E90 | CQuestManager | the header does not declare OnWorldDestruction |
| 0x004A2E90 | CThingManager | does not compile: AddNewThingType in the header calls CClassFactory::AddNewClassType, which the class does not show here |
| 0x004E4045 | CDefPointer | tried together with CTCDExplosiveTrail |
| 0x004E4045 | CTCBase | tried together with CTCDExplosiveTrail |
| 0x004E4045 | CTCDExplosiveTrail | bytes differ: without novtable in the header the destructor stores the class table (62 bytes, game 56) |
| 0x006A11B0 | CTCCarrying | the header does not declare HasCarrySlot |
| 0x0080D750 | CExplosionDef | tried together with CTCDExplosion |
| 0x0080D750 | CTCDExplosion | the header does not declare CreateStaticExplosion, UpdateExplosiveAdditionalImpulse and IsDynamicExplosionFinished |
| 0x009432C0 | CAIBrain | the header does not give the creature under the name the row reads |
| 0x009432C0 | CAIStateGroupBase | does not compile together with the local creature class |
| 0x009432C0 | CAIStateGroup_WorkAtSchool | the header does not declare Update and the functions the row calls |
| 0x009432C0 | CTCGraphicAppearance | does not compile: the class of the header stands in the namespace NGraphicAppearance |
| 0x009432C0 | CTCVillage | does not compile here: the header needs the model of the shared definition classes |
| 0x009432C0 | CTCVillageMember | does not compile here: the header brings CCharString, which the row declares itself |
| 0x009432C0 | CThing | does not compile here: the header brings CCharString, which the row declares itself |
| 0x009432C0 | CThingCreatureBase | the header does not give Workplace |
| 0x009432C0 | CWorld | the header does not give PTimeOfDay |

In 0x009432C0 the local class had the two vectors of `CRightHandedSet` under swapped names. The shared header has Up at +0 and Forward at +0xC, so the row now says `GetForward()` for the vector at +0xC. The bytes are the same.
