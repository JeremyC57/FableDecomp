# C_NTEXT_9: 113 rows on the shared classes, called and named as in the PDBs (smart pointers, wounds, target points, map display, state groups)

Account C link-first kit, 113 rows, small switches in nineteen shared headers, no new inline control (0x006A06E0 keeps the `inline_depth(0)` round its helper, 0x007A4140 and 0x0080E2A0 their `noinline`, all as at HEAD). Drafts of the combined order (lane 1).

**On top.**

- **Three rows hold a helper that is not in Fable.exe.** 0x006A06E0 (`ReferenceConstructor`, the helper of HEAD, with its `inline_depth(0)`), 0x00806AE0 (`CopyTargetPoint`) and 0x009439D0 (`DeleteFilters`). The helper stands in an unnamed namespace and nobody calls it. Measured without it: the object of 0x00806AE0 holds no copy of the constructor, and the object of 0x009439D0 holds no copy of the destructor. The constructor of 0x006A06E0 is an inline member (FableWin.pdb has it in tc_physics_base.hpp, line 27), so nothing but a user of it makes the compiler write it down. Each helper has a comment that says "scaffolding, not retail". 0x009439D0 had a helper of this kind at HEAD; 0x00806AE0 had none. 0x007FDA20 and 0x0080E400 had one at HEAD and do not need it any more: without it their objects hold the function with the bytes of Fable.exe, so it is gone. A fourth comment of this kind is in 0x006B2500: the order of its declarations keeps the section on 16 bytes.
- **One signature is not the one of the PDBs:** 0x00638540 `CThingMapManager::Init` takes `CWorld*`; Ego_r.pdb and FableWin.pdb have `CWorld&`. The shared header, HEAD and the landed caller 0x00507C30 use the pointer. The row keeps it.
- **Two calls keep an old spelling,** the name that the row called has at HEAD; neither called row is in this kit. 0x008326A0 calls `CThingAICreature::UpdateBrain` (0x006D5A90) with a pointer to the output; the PDBs have a reference. 0x0067EE30 calls 0x0067E550 as a global `__unguarded_linear_insert`; in STLport it stands in `std`.
- **Three tests do not run the object of the row:** 0x007332D0 0x00807B70 0x008275B0. Their objects differ from HEAD's in names only. The test holds a copy or a model of the function, as at HEAD. Open work.
- **Four rows joined the list of the order.** 0x007A4140 (`__introsort_loop`) wrote its own copy of `sort_heap`, with other bytes than 0x007A3B60; it calls 0x007A3B60 now. 0x00656E0C (`deque::push_back`) and 0x008326A0 (`UpdateMovement`) call rows that get another name. 0x00656082 (`deque::_M_reallocate_map`) is a protected member in STLport; 0x0065676F calls it by that name now.
- **Nineteen shared headers change,** declarations only, behind switches that are off by default; no layout changes. 2,407 landed rows read them; with the switches off the text that the compiler sees is the same for all of them. The list is below.
- **Four new names stand in one PDB only:** 0x007A3B60 `std::sort_heap`, 0x00806AE0 (the copy constructor of `CTargetPoint`) and 0x00945E70 `CIsSeatWithSpaceOwnedBy::operator()` in FableWin.pdb, 0x00991330 in Ego_r.pdb.
- **Three copies outside the kit differ from their home 0x00655318, and nothing uses them.** The objects of 0x0079C880, 0x0079CF30 and 0x0079D020 (three members of `CTCBulletTime`) hold a copy of the constructor `CIntelligentPointer<CParticleEmitter>(CParticleEmitter*)` with 32 bytes; the home has 31. The copies are the same at HEAD, and the kit does not change these rows. In each object nothing refers to the copy. Home and copy do the same (36 runs each, 3 of 3 planted errors found). DIFFCOPY_OK.txt names them.
- **16 descriptive names:** instances of STLport and `CVectorMap` templates that no PDB name list holds. DESCRIPTIVE.tsv gives the reason of each.

## What was wrong

The rows had names without types (`sort_heap`, `__insertion_sort`), names of another class (`CTCPhysicsNavigator::EnableNavigator` for `CTCDummyVillager::SetRespawnable`), or classes made up for one row (`CTCMapwhoMethods`, `SIcicleRecord_00806ae0`, `CRetailVector_poly0x48`). Many wrote a class again that a shared header has. Callers that use the real names found no home for these functions.

## What to read

- **`CIntelligentPointer<T>`,** 18 constructors between 0x00654893 and 0x00943A30: the member functions of engine/CIntelligentPointer.h, instantiated in the row. The names were right at HEAD.
- **`CThingMapManager`:** 0x00637F40 0x006380C0 0x00638540, and `CTCMapwho::IsToBePlacedInMapwho` 0x0071A6D0.
- **`CDrawQuestInfo`:** 0x006463F0 `OracleSymbolPopFront` (was DetachTarget) and 0x0064F6DC `DrawOracleSymbols`.
- **Target points of the player:** 0x00806AE0 0x008076D0 0x00807B70 0x00809970 0x0080AA60 are the copy constructor and the vector functions of `NPlayerTargeting::CTargetPoint`.
- **Wounds:** 0x00757870 0x00757930 0x00757990 0x00758470 0x00758570 0x007597C0.
- **Names that said something else at HEAD:** 0x006925E0 `CCreatureActionBase::GetPercentageComplete`, 0x006A7100 `CThingFilter_IsOfType`, 0x006A7400 `CThingFilter_IsLyingDown`, 0x0072F0E0 `CTCDummyVillager::SetRespawnable`, 0x007332D0 `CTCCombat::OnHit`, 0x00784B20 `CTCCreatureGroupBoastingCrowd::OnNoBoastsRemain`, 0x00787C07 and 0x00788388 `CTCTrapBase::ManualActivate` and `ManualTrigger`, 0x007BA4F0 `CTCTavernBar::FreeSlot`, 0x008300E0 `CThingAICreature::GetWanderWithInformation`, 0x0083E1B0 `CThingScriptUIDReplacer::GetReplacedUIDScript`. All are in Ego_r.pdb and FableWin.pdb.
- **`CAIBrain::ForceReset`:** two functions with one name: 0x0088BA40 takes a `CBrainOutput&`, 0x0088BB60 takes nothing.
- **The file manager:** 0x00991330 is `` `scalar deleting destructor' `` of `CThreadedFileManager`; it takes in the file of the constructor 0x0098F3A0, where the compiler writes it beside the class table. 0x0122A4D0 takes in the file of 0x01223D20, as at HEAD.
- **Meals and seats:** 0x00945A90 `CAIStateGroup_SitForMeal::GetPCookingPot` and 0x00945B10 `GetPFreeChair` use the shared `CThingAICreature`, `CTCThingOwner` and `std::list`, and call `std::find_if` (0x00945FD0, 0x00946020) with the two search classes of the PDB. The searches had made-up function names at HEAD.
- **Particle database:** 0x00AE8810 `CParticleEmitterDatabase::Save` uses the shared classes and calls `CAFile::GetRelativeFilePath` (0x00998570).
- **State groups:** 0x0094A6D0 0x0094AAC0 0x00949320 (`GoToPub`), 0x0094F090 (`BalverineCornered`), 0x0096D2D0 (`EatAtTavern`), 0x0095A7D0 0x00954C60 0x0095FED0 0x009624D0 0x0097B780, and the event functions 0x00956650 0x0095C680 0x0095C720.

## Shared headers

| header | switch | rows that set it |
|---|---|---|
| engine/CAIBrain.h | FABLE_RETAIL_CAIBRAIN_FORCERESET_OUTPUT_DECL | 0x0088BB60 |
| engine/CAIStateGroup_GoToPub.h | FABLE_RETAIL_CAISTATEGROUP_GOTOPUB_BARPOINT_DECLS | 0x00949320 0x0094A6D0 0x0094AAC0 |
| engine/CAIStateGroup_HoverHornetQueenTakeDamage.h | FABLE_RETAIL_CAISTATEGROUP_HOVERHORNETQUEENTAKEDAMAGE_FINDHITEVENT | 0x0095A7D0 |
| engine/CAIStateGroup_IceTrollPoundGroundAttack.h | FABLE_RETAIL_CAISTATEGROUP_ICETROLLPOUNDGROUNDATTACK_ISSTILLRUNNABLE_DECL | 0x009624D0 |
| engine/CAIStateGroup_SitForMeal.h | FABLE_RETAIL_CAISTATEGROUP_SITFORMEAL_GETPCOOKINGPOT_DECLS | 0x00945A90 0x00945B10 |
| engine/CCreatureAction_UnsheatheWeapons.h | FABLE_RETAIL_CCREATUREACTION_UNSHEATHEWEAPONS_SHOULDPLAY_DECL | 0x008B7ED0 |
| engine/CGameCameraManager.h | FABLE_RETAIL_CGAMECAMERAMANAGER_GETNOCONTROLMOVEMENTTIME_DECL | 0x00697710 |
| engine/CPersistTraits.h | FABLE_RETAIL_CPERSISTTRAITS_CINTELLIGENTPOINTER_CTHING_BINARYOUT_DECL | 0x006C9A10 |
| engine/CRegionMinimap.h | FABLE_RETAIL_CREGIONMINIMAP_GETREGIONMINIMAPTEXTURE_DECL | 0x0066CAF0 |
| engine/CTCBerserk.h | FABLE_RETAIL_CTCBERSERK_SETANIMATIONTIME_DECL | 0x0078BE60 |
| engine/CTCCoopSpirit.h | FABLE_RETAIL_CTCCOOPSPIRIT_SCORE_MOVEMENT_DECL | 0x0066FAE0 0x0066FB00 0x0066FB20 |
| engine/CTCEntityEvents.h | FABLE_RETAIL_CTCENTITYEVENTS_HASEVENT_DECL | 0x00954C60 0x00956650 |
| engine/CTCStockItem.h | FABLE_RETAIL_CTCSTOCKITEM_SETPRICE_DECL | 0x008ABBF0 |
| engine/CTCTalk.h | FABLE_RETAIL_CTCTALK_GETATTITUDE_DECL | 0x006E3180 |
| engine/CTCTargetingPlayer.h | FABLE_RETAIL_CTCTARGETINGPLAYER_STATREGISTERCLASS_DECL | 0x00802370 |
| engine/CTCTavernBar.h | FABLE_RETAIL_CTCTAVERNBAR_FREESLOT_DECL | 0x007BA4F0 0x00949320 |
| engine/CThingMapManager.h | FABLE_RETAIL_CTHINGMAPMANAGER_CLEAR_DECL | 0x006380C0 0x00638540 |
| engine/NParticleEngine_CParticleEmitterDatabase.h | FABLE_RETAIL_CPARTICLEEMITTERDATABASE_SAVE_DECL | 0x00AE8810 |
| engine/NPlayerGui_CDrawQuestInfo.h | FABLE_RETAIL_CDRAWQUESTINFO_DRAWORACLESYMBOLS_DECL | 0x0064F6DC |

## Tests

- 110 rows have a test that runs the code of the row: 101 link the object of the row, 9 take in its source because the function or its search class belongs to an unnamed namespace (0x006F2B30 0x00751610 0x007FDA20 0x0080E2A0 0x0080E400 0x00856E50 0x00945A90 0x00945B10 0x00945E70). 3 keep a test with a copy (named on top).
- **Control.** 1,767 objects with one error each in the function of the row: the tests failed on 1,597.
- The changed objects that pass are listed with their reason in controls.tsv. The kinds: a larger stack frame, a flag of another value than 0 or 1 where only true or false counts, a word that nobody reads, a copy of a word that still has the right value, and a case that the test does not have.
- In the nine tests that take in the source, 90 of 90 changed sources fail.

## Proof

- **Bytes.** All 113 rows equal Fable.exe over their whole length, and every call and data reference goes to the address it has in Fable.exe.
- **Tables.** 28 objects of the kit hold class tables. Every slot and every length agrees with Fable.exe (vtgate2.py, vtown.py), and slot 0 of each table was read apart (slot0.py).
- **Against Fable.exe alone.** The object of every row was compared with Fable.exe itself, not with an older object of ours: exe.py says 113 of 113 rows equal (all bytes, all targets), retail.sh 113 of 113 (exception tables, strings and unwind blocks too). Three rows (0x00751610 0x0080E2A0 0x00945E70) were given to retail.sh with the whole name in their Leaf line, because the line stops before the number of the unnamed namespace.
- **Copies that the rows use.** 0 used copies differ from their home (copies.py, homes.py).
- **Copies outside the kit (step 6b).** 0 clashes. 67 names are new in the kit; 44 objects of landed rows outside write copies of them, 41 identical, 3 listed as different: the three unused copies named on top (DIFFCOPY_OK.txt, logs/control/emu_00655318.txt).
- **One line of the clash list is not a clash:** the constructor of `CThreadedFileManager` stands in the object of 0x00991330 because that row takes in the file of 0x0098F3A0. The link takes one file for both; strongdef_check counts 0 clashes.
- **Selection change (step 7d).** 113 rows measured, 102 unchanged. Ten homes go from strong to pick-any: 8 are template functions or members of class templates (0x0067B7B0 0x0067B7E0 0x0067EE30 0x007597C0 0x007A3B60 0x008076D0 0x00809970 0x0080AA60), 1 is a deleting destructor (0x00991330), 1 is the copy constructor of `CTargetPoint`, which the compiler writes itself (0x00806AE0, HOME_CHANGE.tsv; it stands on the MAY list of home_change.py). One goes from pick-any to strong: 0x006A7100, written in thing_search_filters.cpp (TO_STRONG.tsv).
- **Step 7b (owner link).** No unresolved name and no double definition is gained.
- **Tests.** 113 rows have a test and pass it with the text of the kit (kit_tests.log).
- **Call targets (step 4c).** 546 references read, 0 to a wrong address or value.
- **Things (ROWDATA).** 113 rows read, 35 constants, strings and tables compared, 0 differ.
- **Local models.** local_models.py: 113 sources, 3 new models: `CThingFilter_IsLyingDown` (0x006A7400), `CIsSeatWithSpaceOwnedBy` (0x00945B10) and `CAIStateGroup_EatAtTavern` (0x0096D2D0). No shared header declares one of them.

**Names closed.** EXPECTED_MOVES.tsv has 86 addresses that got a name: 62 end as agree_pdb, 14 end as agree_descriptive, 10 end as agree_std.

**NONAME lines** (calls to a name without a home, in the objects of the rows): none.

**LEFT.tsv.** No line: the build proved all 113 rows that have a HEAD object.

**Not checked.** The game was not run.

**Gate.** The full gate passed on FullDecomp-C 57f1f20da2; stage sha 52473ab225782b188f969318bfbcfe4097757937.

## Landing

- Queue subject: land: smart pointers, wounds, target points and state groups stand on the shared classes under their real names
- Body: 113 rows. The rows use the shared classes instead of classes written for one row, and have the names of the PDBs. Nineteen shared headers get declarations behind switches. 110 rows get a new test that runs the code of the row.

## Local classes that stay

Classes that a row still declares for itself although a shared header has a class of that name. All of them stand in the same row at HEAD. The first table is the one the check before the build lets through.

| row | class | why it stays |
|---|---|---|
| 0x00757870 | CWoundMorphs | engine/CWoundMorphs.h declares neither GetPRandomWoundForLocation nor a mutable Morphs; no switch for them |
| 0x00757870 | CVectorMap | member of the local CWoundMorphs; with engine/CVectorMap.h (Update, Count) the function has 178 bytes instead of 182 |
| 0x00757930 | CWoundMorphs | engine/CWoundMorphs.h declares neither GetPWoundWithIndex nor a mutable Morphs; no switch for them |
| 0x0088BA40 | CAIBrain | engine/CAIBrain.h has no UpdateStateGroup and engine/CAIStateGroupBase.h no CleanupMain; compile errors C3861, C2039 |
| 0x0088BA40 | CAIStateGroupBase | as CAIBrain |
| 0x0088BA40 | CBrainUpdateZone | member type of the local CAIBrain |
| 0x0088BA40 | CMainGameComponent | member type of the local CAIBrain |
| 0x00829D90 | CDateAndTime | engine/CDateAndTime.h has no operator> (0x009E9BE0) and its default constructor is another function (0x009E9AB0); no switch for them |
| 0x00829D90 | CAFile | engine/CAFile.h takes GetFileModifiedTime only together with engine/CDateAndTime.h |
| 0x00829D90 | CRegionMinimap | engine/CRegionMinimap.h declares neither Initialise, IsValid nor CreateRegionMinimapTGAFile; no switch for them |
| 0x00829D90 | CMiniMapDisplay | holds the local CRegionMinimap; in engine/CMiniMapDisplay.h the member is another type |
| 0x008B7ED0 | CTCCombat | UnsheathingWeaponType is private in engine/CTCCombat.h and the header has no function or switch that sets it |
| 0x007BA8C0 | CTCTavernBar | with engine/CTCTavernBar.h the row is EQUAL, but the expanded GetJug leaves a copy under the name of the strong home 0x007B9F60, a clash |
| 0x008326A0 | CAIBrain | engine/CAIBrain.h does not declare IsReadyToRunStateGroupWithHigherScriptPriorityThan; no switch for it |
| 0x008326A0 | CThingAICreature | engine/CThingAICreature.h does not declare UpdateBrain; no switch for it |
| 0x008326A0 | CThing | the base of the local CThingAICreature |
| 0x008326A0 | CVectorMap | a member of the local CThing |
| 0x008326A0 | ETCInterfaceType | the key type of the local CVectorMap |
| 0x008326A0 | CTCScriptedControl | engine/CTCScriptedControl.h declares neither InterruptControl nor Update(); no switch for them |
| 0x008326A0 | CTCLook | does not compile here: engine/CTCLook.h brings the shared CThing and needs the shared definition classes |

These are not on the list of that check, because they are templates, enumerations, member classes or search classes:

| row | class | why it stays |
|---|---|---|
| 0x00757870 | pair, CKeyPairCompareLess | belong to the local CVectorMap of the row |
| 0x00757870 0x00757930 | EBodyLocation, CEntry | belong to the local CWoundMorphs |
| 0x00807B70 | CTargetPointIsNotEnemyOfThing | tried with engine/TargetingPlayerSupport.h: the same bytes, but the row then needs some sixty switches of the target list and its object gets many copies of other functions |
| 0x008275B0 | CReplaceSerialise, CFileFormatHeightMapCell | not compiled with engine/CFileFormatBrush.h: read only; its CReplaceSerialise declares neither GetMaxSize nor ConvertToThisVersion, which the row calls |
| 0x00856E50 | CGetActiveStrikeEventThatIsFirstToFinish | tried with engine/CCombatActionBase_STLHelpers.h: error C2440, GetResult gives a constant event there |
| 0x008326A0 | pair | belongs to the local CVectorMap |

A search class or a member class that no shared header has stands in the row that uses it: 0x006A7400 0x006A7530 0x007FDA20 0x008275B0 (`COldFileFormatHeightMapCell6`) 0x0080E2A0 0x0080E400 0x0088BA40 0x008326A0 (`CMovement`) 0x00945A90 0x00945B10 0x00945E70 0x00954C60 0x00956650 0x0096D2D0.
