# C_NMIX_24: 78 functions stand under retail's names and call their neighbours by the names of the PDBs

Account C kit (second builder machine). 78 changed rows, 12 changed and 4 new shared headers (engine/CTCSoundAtmosphere.h landed with C_NTEXT_1, word for word), no new row. Built with `respell_batch.py prep / build` at a9f98105db, gated at 9de50bd954.

**On top: what needs reading**

- **13 rows change their compiler flags** (`CATALOG_EDITS.tsv`): 0x00AE3920 gets `/Gr`, and the 12 rows of `CTriangleStripifier2` get `/GS`. Without `/GS` the copies of 0x00F3C990 and 0x00A96F00 have no stack cookie, which Fable.exe has. The own bytes of the rows are the same with both sets.
- **12 shared headers get declarations** behind switches that are off by default and that only rows of this kit set, so no other file reads another text: `C3DAnimationStats.h`, `C3DGroup2.h`, `C3DMeshObject.h`, `CAIBrain.h`, `CAIStateGroupBase.h`, `CAIStateGroup_LightHomeCandle.h`, `CAIStateGroup_StealthSeekEnemy.h`, `CAIStateGroup_TavernKeeper.h`, `CCombatActionBase.h`, `CTCShopKeeper.h`, `CTCTavernBar.h`, `CTCWeaponTrail.h` (all in `rebuild/include/engine`). Each function has its access from the PDBs; no layout changes. The declarations that the kit needs in `CParticleProgram.h` and `CThingAICreature.h` have landed with other kits. The size check at the end of `CTCTavernBar.h` keeps the line number in its name (`FABLE_STATIC_ASSERT_AT`).
- **4 new shared headers** for classes that had none, from the class records of FableWin.pdb and the sizes of Ego_r.pdb: `CCreatureAction_DragonFlyInto.h`, `CIsCandleNeedingChanging.h`, `CNearestBuildingWithProperty.h` and `NAnimationEvents_CIsEventIndexEqualTo.h`. A fifth one, `CTCSoundAtmosphere.h`, landed with C_NTEXT_1 letter for letter and is not in this kit any more.
- **C_NENGINE_1 has landed;** its text of 0x0065B854 has no copies of `_M_create_node` and `insert` any more that differ from 0x0065F317 and 0x0065FCCA, which get their true names here: step 6b gives 80 objects and 0 clashes (`logs/step6b.txt`).
- **engine/CAIBrain.h:** `Update` is declared by the switch of C_ONE_09, `FABLE_RETAIL_CAIBRAIN_UPDATE_ONE`, which 0x0088BCB0 sets beside this kit's own; no function is declared twice in the header.
- **Every row has a test of its own code:** 70 tests link the object of their row, 8 compile its source, because a name of an unnamed namespace can not be linked from another file (0x00783380, 0x00859A70, 0x0085AFD0, 0x0085B0D0, 0x008686E0, 0x008687A0, 0x00868A80, 0x008F4B00). 76 are new. Two are those of HEAD, which link the object already: 0x00A868C0 with 60 more meshes, 0x00AE3920 with the filled stack and a check that the table of the bones stays as it is. The stack is filled before each call, so that a lost start value shows (with 0x5A; in the `CTriangleStripifier2` tests with 0x5A, 0xA5 and 0 in turn). There is no `MODEL_TESTS.tsv`.
- **One wrong name stays, because its caller is in another kit:** 0x0088BAC0 `IsReadyToRunStateGroupWithHigherScriptPriorityThan` takes an `EScriptAIPriority` in all three PDBs. The caller 0x008326A0 (C_NMIX_23) binds the form with `long`; both have to change together.
- **One caller outside the kit still has the old name of 0x00773C00.** `CTCShop::SetStockState` takes `CTCShop::ESTOCK_STATE` now, so the row 0x007751A0 has to call that form. That is for a later kit; the table line of the old form stays until then. The two other callers that bound the form with `long`, 0x00927DF0 and 0x00927EA0, are rows of this kit.
- **8 rows joined after the first check,** because their callers or homes change here: 0x00927DF0 and 0x00927EA0 (see above); 0x00946730 `IsCandleInNeedOfChanging`, which all three PDBs have as `(const CThing&) const`, with its callers 0x00946850 and 0x00946C60; 0x009B4A20, which is `CArray<unsigned short>::push_back` and not the one of `std::vector`, with its caller 0x00A868C0; 0x00AE80F0 (below). Of all sources that name such an array and `push_back` only 0x00A868C0 called the vector's form (16 compiled). 0x00A868C0 keeps its flag /d2inlT52: with the appends written in `CArray` VC7.1 gives Fable.exe's bytes at 52 to 61. The rows 0x00A86110 and 0x00A86CD0 include its file and join in the build; their functions have all their bytes with the new text (1,967 and 331, `logs/thin_a868.log`).
- **Three rows of the order's 73 are not in the kit.** 0x008F3020 landed in C_GETSUBDEF_3 with the right calls; nothing was left to do. 0x00477428 is `vector<float>`'s copy constructor and stands under `vector<void*>`. When it takes its true name, 20 landed rows hold a copy of that function which differs from it and which their code calls, and gate step 6b stops. C_NCURE_18 and C_NCURE_19 cure 18 of them; 0x006B6010 and 0x008894A0 have no cure yet. 0x004773F1 calls 0x00477428 and goes with it. Both are for a kit after those two.
- **0x00AE80F0 `vector<C3DGroup2>::reserve` joins** as the last row that bound the copy constructor of `CArray<C3DVertexBlend2>` to 0x00AE5D80, which is the one of `std::vector<C3DVertexBlend2>`. It is on the shared headers now, with the same bytes, and has a test of its own object. The copy constructor of `CArray` is the 19 bytes at 0x00AE6660, which nothing in Fable.exe calls; the unused copies in eleven rows equal it, and `NOHOME_BOOK.tsv` says so. 0x00AE5D80 has one name now.
- **Two lines for names that landed rows outside the kit still use:** `NOHOME_BOOK.tsv` books `std::fill_n<unsigned long*>` at 0x0043E060 for the unused copies in 0x009AFB90 and 0x00AE2E20 (30 bytes, equal there). It also books `std::vector<unsigned short>::push_back` at 0x009B4A20 for the 14 unused copies in 0x009AF7A0, 0x00B6EDF0, 0x00B7A880, 0x00B7A8B0, 0x00B7ADD0, 0x00B7AE00, 0x00BE3970, 0x00BE42D0, 0x00BE4660, 0x00BE4FE0, 0x00F3BDD0, 0x00F3C990, 0x00F3D320 and 0x00F3E6B0: 52 bytes, equal to Fable.exe there with every call target; the address itself keeps `CArray<unsigned short>::push_back`, the name of the PDBs.
- **New `#pragma optimize` lines,** each between `#ifdef _MSC_VER` and `#endif`. They set the mode in which VC7.1 writes copies at the end of the unit, so that these equal their homes; no function of a row changes with them:
  - 0x0056AD40: `optimize` size mode for the kept copy of `SetStaticCast` 0x0042A2DB.
  - 0x0065F056: `optimize` speed mode for the unused copies of 0x0050C060 and 0x0050F890.
  - 0x00717F90 and 0x007B9F60: `optimize` size mode for the deleting destructor 0x0065D7BA. In 0x00717F90 the constructor is specialised with its own empty body in front of the line, so that it stays speed code at a multiple of 16. 0x0065D795 gets the same from the shared header `CIntelligentPointer_SizeDeletingDtor.h`.
  - 0x008686E0 and 0x008687A0: `optimize` size mode for the unused copies of 0x004292C0 and 0x005BA9BE.
- **Selections: 4 functions go from strong to pick-any** (0x0065F317, 0x0065FCCA, 0x006604D1, 0x00AE8490), all members of class templates (section 2).
- **Clean portable C++.** No assembler, no `volatile`. Marks for the compiler, each taken away once on a trial object (`logs/marks.log`):
  - 0x0056AD40: a specialisation of `CCountedPointer<CList>::SetStaticCast` with `__declspec(noinline)`, new here; without it `Activate` has 4,289 bytes instead of 4,284. The two conditions `&& true` and `false ||` stood at HEAD, with their explanation.
  - 0x00F3E120: a specialisation of `std::uninitialized_fill_n<long*>` with `FABLE_FORCEINLINE`, new here; without it the copy of 0x00440F00 has 280 bytes instead of 276.
  - 0x00F3E120: **two STLport loops for `CArray<long>` are written with `while` instead of `for`, new here. This form was chosen because it fits, not proven to be retail's.** With STLport's `for` the copies of 0x00AFE5C0 and 0x00AFE4B0 have 46 and 42 bytes instead of 115 and 127. The unit also holds the functions 0x00F3C990 (`FillInPolygons`), 0x00F3BDD0, 0x00F3D320 and 0x00F3E6B0, written like their own rows, as at HEAD.
  - 0x00783380: `FABLE_FORCEINLINE` on `GFRandom` and `WrapAngle` stood at HEAD; with plain `inline` the function has 753 and 727 bytes instead of 768.
- **Used copies that differ from their home:** 0 new. At HEAD 203 copies in 17 rows were used and differed. Unused copies that differ from their home: 18, with the same bytes and targets as at HEAD, 83 at HEAD.

## 1. What changes, and why

**Problem.** The functions stood under stand-in names or in classes that the rows wrote for themselves, so a link would not have joined callers and functions.

**Change.** Every function and every callee has the name of the PDBs, or the name of the STLport template that it is. HEAD's texts of these rows (without 0x00AE80F0) define 422 classes themselves; 273 of them, in 50 rows, stand in a shared engine header too, 40 more are STLport's own (`logs/localdefs_head.txt`). 3 are left (`logs/localdefs.txt`, section 3). Some of the wrong names that end here:

| Row | Old name | Name now |
|---|---|---|
| 0x0043E060 | `std::fill_n<unsigned long*, ..>` | `std::fill_n<float*, unsigned int, float>` |
| 0x006604D1 | `ListWrapper_006604d1::ListPushFrontWrapper_006604d1` | `std::list<CIntelligentPointer<CThingBuilding> >::push_back` |
| 0x006F9720 | `CAnimationEventQuery_006f9720::AnimHasEvent` | `NAnimationEvents::CManager::AnimHasEvent` |
| 0x0088B910 | `CKeyedRecordOwner0088b910::FindLastRecordBelow` | `CAIBrain::GetUpdateZone` |
| 0x008FCF50 | `C008fcf50::M` | `CAIStateGroupBase::ClearTerminateFlag` |
| 0x0094FEB0 | `DragonMethods::StayIdleAndTurnToFace` | `CAIStateGroup_JackDragon::StayIdleAndTurnToFace` |
| 0x00946730 | `IsCandleInNeedOfChanging(CThing*)` | `IsCandleInNeedOfChanging(const CThing&) const` |
| 0x009B4A20 | `std::vector<unsigned short>::push_back` | `CArray<unsigned short>::push_back` |
| 0x00B54100, 0x00B54210 | `CEngineWeatherRendererMethods` | `CEngineWeatherRenderer::RenderRainBox`, `RenderSnowBox` |

No function changes a byte.

**Wrong calls that the shared headers showed.** They stood behind class tables written in the rows, where no name is compared:

- 0x008F47E0 calls `CTCPhysicsBase::EnablePhysics` (slot 36) and `ResetPosition` (slot 31); the text said `SetFlying` and `SetPosition`.
- 0x0088BCB0 asks the state group `IsStillValid` (slot 5) and `IsTimingCritical` (slot 7) and starts it with `OnActivate` (slot 2); the text said `IsRunnable`, `UpdateEveryFrame` and `Start`. The brain runs its own process with `RunSuspendableProcess` (slot 1); the text said `SuspendableProcess`, which is slot 4. The number it takes from the creature is `CThing::UniqueID`, the flag is `AISuspended`.
- 0x00969470 waits with the brain's `SuspendSuspendableProcess` (slot 2); the text said `WaitForNextUpdate`, a name that no PDB has.
- 0x00783380 sets `LevelPersistent`, `AllowedToFollowHero` and `FollowHeroThroughTeleporters`; the text said `InCrowd`, `NoLOD` and `IsCrowdMember`. The component that turns the villager is `CTCPhysicsBase`.
- 0x008F4B00: slot 62 is `GetFrameUpdateTime`, and the two values of the animation set are `CurrentPercentageComplete` and `LastPercentageComplete`.

## 2. Evidence

On the built objects (stage of this kit, the objects of the LAND_BUILDER run):

- Against Fable.exe alone, every byte and the target of every relocation: exe.py 80 of 80 equal, retail.sh 80 EQUAL. The names with a number of an unnamed namespace are read from logs/names_here.tsv; logs/names_open.tsv has them whole with the number left open. Two functions of Fable.exe have the name `GetPActionAnimSet` in an unnamed namespace, 0x00693250 and 0x008F4AA0, with equal bytes; 0x008F4B00 calls 0x008F4AA0 (the call at offset 83 in Fable.exe), so that is the address in the list.
- LAND_PRE=1: KIT_C_NMIX_24_PRECHECK_PASS; LAND_BUILDER=1: KIT_C_NMIX_24_BUILDER_PASS (logs/land_check.log), 45 moves, 0 addresses gain a spelling outside; tests 80 rows, 0 not PASS (logs/kit_tests.log). Step 6b lists no copy outside the kit.
- Steps 7c and 7d on the objects of HEAD and of the build: 80 pass, 0 stop. Call targets: 1,003 references, 0 BAD, 0 without a home or binding.
- home_change.py --report: 80 measured, 4 changed (0x0065F317, 0x0065FCCA, 0x006604D1, 0x00AE8490, named below), 76 unchanged.

On the trial objects, before the build:

- All 78 rows are equal to Fable.exe: `copiesonly.py --retail` compares every byte, the target of every relocation, the EH tables and the strings with Fable.exe alone: 78 EQUAL, no unknown name (`logs/retail.tsv`).
- Checks before the gate, with the kit applied at a9f98105db, on trial objects: pre-check PASS with 45 addresses that move in the name tracker; step 3d 0 orphans, 20 outside copies booked and equal (`logs/orphans.txt`); step 4c 1,003 call targets, 0 wrong (`logs/call_targets.txt`); step 4d 0 rows differ; steps 7c and 7d pass for all 80 objects (the two thin rows 0x00A86110 and 0x00A86CD0 are the other two); section alignment as at HEAD in every row; 1,513 names with an access letter, 0 wrong.
- Behaviour tests: 80 of 80 pass (`logs/tests.txt`); the 70 that link the object of their row do not link without it. Deliberate errors: in a copy of the finished test program one place of the row's function was changed, one at a time: every store to memory was taken out, every conditional jump turned round, and up to twelve displacements and constants a row changed (`logs/ctl.log`; displacements from `esp` and `ebp` and the targets of calls and jumps were left alone). 1,673 of 1,938 are noticed, at least one in each of the 70 rows. The 8 tests that compile their source notice all 95 wrong versions of it (`logs/ctls.log`).
- Class tables, gate step 6: the 9 rows that write class tables have the right function in every slot; 5 of them had wrong ones at HEAD (`logs/class_tables.txt`).
- The 12 changed headers with their switches off: the text of all 4,078 landed rows that read them, sources and tests, is the same (`logs/readers.txt`).
- Strong to pick-any: 0x0065F317, 0x0065FCCA, 0x006604D1 and 0x00AE8490 are members of class templates, which the compiler makes only so. FableWin.pdb has `push_back` of the list in STL's own `list` (lines 716 to 718) and that of `CArray` in `lib_array.hpp` (lines 44 to 47), so both are inline there; the other two have no function of the same name in FableWin.pdb.
- Five new own names stand in no PDB; all are instances of STLport 4.6 templates and get their lines in `descriptive_names.tsv`: 0x0043E060, 0x0056D130, 0x0065F317, 0x0065FCCA, 0x006604D1.

## 3. Not checked, and open work

- One local class stays although an engine header has the name. Two more have no header: `CThingFilter_IsValidCombatSpline` (0x0085AFD0, with 0x0085B0D0 in one file) and `CGetMatchingStrikeEndEventName` (0x00859A70) belong to the unnamed namespace of one source file of Fable.exe.

| Row | Class that stays | Why |
|---|---|---|
| 0x0088BAC0 | `CAIBrain` | the PDBs give the first parameter of the function as `EScriptAIPriority`; the caller 0x008326A0 (C_NMIX_23) binds the form with `long`. With the declaration of the PDBs in the header the function has all its 155 bytes too; the name changes in C_NMIX_23, together with the caller |

- The deliberate errors that no test catches: 265, each with its place, its change and its reason in `logs/miss.tsv`. 92 only give nothing back to the heap. 22 are in 0x00F3D200, a check of a debug build: it counts in lists of its own and gives nothing back. The others: a search has found its key already, because the thing's bit for the component is set; a value that is overwritten before it is read, that nobody reads, or that stands there already; more room than asked for; filling that nothing runs. In 0x00F3EA50 one way is never run by the test (+2E5 to +2F8): a section without a triangle.
- Seen outside the kit: 0x00956A70 and 0x00962AF0 call slot 29 of `CTCTargetingBase` `GetPTargetedThing`; it is `GetPBestEnemyCreatureForAttack`.
- Names of an unnamed namespace join only inside one file, as at HEAD: 0x00859A70 calls 0x0085B720, 0x00856780, 0x00859040 and 0x00858E00, which stand in files of their own, and 0x00859EF0 (not in this kit) calls 0x0085B0D0. One source file for all of them is later work.
- 0x0093B740: the second assignment of `PEnemy` is written out as `SetPItem(GetPItem())`, because VC7.1 calls `operator=` there and Fable.exe has it expanded; HEAD had a made-up member with a forced inline mark for it.
- Header `CNearestBuildingWithProperty.h` and `NAnimationEvents_CIsEventIndexEqualTo.h`: other landed rows (0x0065846C, 0x0065D750, 0x00658E38, 0x0065F5D2; 0x006F95A0, 0x006F96C0, 0x006F8EA0, 0x006FB240) still write these classes themselves; they can take the headers later.
- The order of functions in a linked image.

## Used copies that call a name without a home (NONAME, `usedcopies.py`)

None: no used copy differs or calls a name without a home (`logs/copies_kit.txt`).

## Copies that differ from their landed function at HEAD already

18, none of them used, each with the bytes and targets of HEAD: 5 in 0x0056AD40, 1 in 0x00868A80 and `__uninitialized_copy<const long*, long*>` in the 12 rows of `CTriangleStripifier2` (`logs/copies_kit.txt`).

## Landing
- Queue subject: `land: 78 functions stand under retail's names and call their neighbours by the names of the PDBs (C_NMIX_24)`
- Body: `The functions stood under stand-in names or in classes that the rows wrote for themselves. They take the names of the PDBs or of the STLport templates that they are, on the shared headers. 78 rows change; 12 shared headers get declarations behind switches that are off by default, 4 are new. 13 rows get the compiler flags that their copies need. No function changes a byte.`
