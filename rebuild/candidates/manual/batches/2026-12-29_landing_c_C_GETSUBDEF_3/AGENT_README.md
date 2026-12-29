# C_GETSUBDEF_3: 16 rows use the shared body of the lookups they call, GetSubDef<CWeaponDef> above all

Account C kit, made on C's second machine. 16 rows, 15 tests that run the row's own function (14 new, 1 added to a landed test), 4 shared headers, each with one new switch that is off by default. No own function changes a byte. Built with VC7.1 RTM (cl 13.10.3077) at 6f19eb851e, gated at ecbd95c0eb. It stands on C_WHDR_ENG (text of engine/NThingShot_CTCShotDefinitionBase.h) and C_GETSUBDEF_1 (0x005CBC36); both have landed.

**Used copies that differ from their home** (uc_count.py, all 16 rows)

| | HEAD | now |
|---|---|---|
| in total | 25 | 12 |
| of these new | | 0 |

The 12 that stay are all in 0x0041E6D3, as at HEAD (section 3). Unused copies that differ and are new: 0.

**Two pairs of HEAD stay, and one early check lets them through.** `CCountedPointer<CComponent>::DeleteData` 0x00428B10 (row 0x0041E6D3) and `CAtmosProcess::MixAtmos` 0x006B1900 (row 0x006B1D30): a pick-any copy in the row beside a strong home. The check is clash_t.py, in this builder's own build line, before the build. It lets a pair pass only if the objects of the same rows at HEAD have it too, with the same name, home, row and selections of copy and home (the user's answer of 2026-12-28 for this check: "Let old ones through"). List: logs/HEAD_PAIRS.tsv; control, one pair that HEAD does not have stops it: logs/HEAD_PAIRS_CONTROL.txt. The full gate is unchanged and knows no such list. Step 6b of the pre-check, on the objects that it compiles from the kit: 0 clashes; it lists the same two pairs as HEAD's own debt ("2 HEAD debt") and nothing else.

**On top: what needs reading**

- **1 test holds a copy of the logic (MODEL_TESTS.tsv): 0x0041E6D3.** That landed part is no evidence for the row and stays open work; the part added here runs the row's own function, but only the head and the two cases that call the lookups.
- **The fault.** Each of these rows had a function of its own under the name of a lookup, often a stand-in that called a function which does not exist. Where it was strong, a full link stops with LNK2005; where it was pick-any and different, the linker may take the wrong one. Now each row has the home's own text as a pick-any copy with the home's bytes.
- **One home changes its selection, strong to pick-any: 0x0042B1A6,** `CDefClassBase::GetSubDef<CWeaponDef>` (HOME_CHANGE.tsv). It is a member template; FableWin.pdb has its lines in a header, lib_definition_manager.inl 59-69 (ui_manager.obj, function 786). An address taken in an unnamed namespace makes the compiler write it (`Fidelity: scaffolding` in the file); nothing calls that function.
- **A wrong name in 0x008C89D0:** the call at 0x008C8C04 goes to 0x007BED30, `NThingShot::CTCShotDefinitionBase::SetKnockDown(bool)`, not to `CTCPhysicsNavigator::EnableNavigator` (section 2).
- **The home 0x007BED30 keeps its stand-in name until C_NMIX_11.** Until then the call binds by address only: no landed function defines the name (a NONAME case, cured by C_NMIX_11); step 6b does not stop at it. The old line `?EnableNavigator@CTCPhysicsNavigator@@QAEX_N@Z` -> 007bed30 in reloc_bindings.tsv goes: 0x008C89D0 is its only witness.
- **Five addresses move in the name tracker, all announced in EXPECTED_MOVES.tsv.** Four callees keep only their PDB name, because the kit takes away the last stand-in spelling (split_fixable to agree_pdb): 0x00593666, 0x007C0E80, 0x007EA960, 0x0084B010. 0x007BED30 goes from split_unknown to split_fixable: its PDB name is known now, its row still has the stand-in.
- **0x005C3180, 0x006B1A20, 0x006B1D30 and 0x007F53B0 join** from C_NCURE_6 and C_NCURE_7. Their copies of the same two lookups were pick-any and different; once the others are pick-any too, step 6b would find a clash with them.
- **0x005C3180, 0x008C89D0, 0x008F3020 and 0x007F98E0 are written anew** on the shared classes. 0x006B1F30 and 0x006EA5F0 also lose stand-in code in their bodies: the counting of references by hand and a copy of the component search. The others change declarations, switches and names.
- **Names that were stand-ins or numbers at HEAD:**
  - 0x007F53B0: the test of a theme for an atmosphere is `CSoundThemeDef::ContainsAtmos`, public, `bool (CCharString) const` in the member records of the class in Ego_r.pdb, FableWin.pdb and Ego_d.pdb. No list of public symbols has it, only the type records.
  - 0x006B1A20 and 0x006B1D30: `CAtmosProcess::EDayNightState` is nested in the class and has NONE 0, DAY 1, NIGHT 2 in the three PDBs. HEAD's comment in engine/CAtmosProcess.h said that no source has the values; it is corrected.
  - 0x007F98E0 `TARGETING_MELEE`, 0x005C770C `WC_HEAVY` and `WC_LIGHT`: the shared headers have these enums.
  - 0x008954A0: slot 11 of `CScriptThing` is `GetPThing` (engine/CScriptThing.h), the row called it `GetThing`. The component comes from `GetTC<CTCEntityEvents>`, as in FableWin.exe 0x02A6A35A; the cast to it is gone. The cast of the target to `CThingCreatureBase` is a `static_cast` now and stands where FableWin.exe has it (0x02A6A18C).
- **Local classes that stay** although a shared header has the name (none is new): section 3.

The three tests of the owner, in one line each: *matches retail:* own functions and every cured copy have the bytes of Fable.exe. *Behaves as retail:* every row has a test that runs its own function from its object. *Clean portable C++:* the stand-in bodies of the lookups are gone, and 74 local classes gave way to their shared headers; no new pragma outside `_MSC_VER`, no asm, no volatile.

## 1. The rows

Homes: `GetSubDef<CWeaponDef>` 0x0042B1A6, `GetSubDef<CObjectAugmentationsDef>` 0x0042AF9E, `GetSubDef<CTargetingDef>` 0x007EA960, `GetDef<CSoundThemeDef>` by name and number 0x006B25E0, `GetDef<CExpressionDef>` by name 0x00593666, `GetDef<CCreatureGenerationFamilyDef>` by index 0x0074D220, `GetAllThingsInRoughArea<const CThingBuilding, .., CThingFilter_None>` 0x006B2720, constructor of `CEventExpressionPerformedTo` 0x0084B010.

| Row | Function | Its bytes, equal | Home called, at | Copy at HEAD |
|---|---|---|---|---|
| 0x0041E6D3 | `NUISystem::CManager::Action` | 35,651 | 0x0042B1A6 at 0x00423660; 0x0042AF9E at 0x0041E896, 0x00424769 | both strong, equal |
| 0x0042B1A6 | `CDefClassBase::GetSubDef<CWeaponDef>` | 162 | the home | strong |
| 0x005C3180 | `CTCInventoryWeapons::GetActiveProjectileWeaponDamage` | 186 | 0x0042B1A6 at 0x005C31BE | pick-any, 26 bytes, different |
| 0x005C770C | `CTCInventoryWeapons::ConstructWeaponDescriptionWeight` | 519 | 0x0042B1A6 at 0x005C777C; 0x0042AF9E at 0x005C77A5 | both strong, equal |
| 0x006B1A20 | `CAtmosProcess::UpdateDayNightAtmosSounds` | 769 | 0x006B25E0 at 0x006B1AC6, 0x006B1C36 | pick-any, 121 bytes, different |
| 0x006B1D30 | `CAtmosProcess::SetAtmosSoundsAsMuted` | 507 | 0x006B25E0 at 0x006B1DB6 | pick-any, 121 bytes, different |
| 0x006B1F30 | `CAtmosProcess::UpdateInsideBuildings` | 811 | 0x006B2720 at 0x006B202D; 0x006B25E0 at 0x006B21E7 | strong, 63 and 30 bytes, different |
| 0x006EA5F0 | `CCombatManager::IsTargetOverriddenByAttemptedFacingDirection` | 383 | 0x0042B1A6 at 0x006EA6E0 | strong, 25 bytes, different |
| 0x007F53B0 | `CTCSoundAtmosphere::FrameUpdate` | 424 | 0x006B25E0 at 0x007F546F | pick-any, 121 bytes, different |
| 0x007F98E0 | `CTCTargetingSpirit::OnInitialActivate` | 114 | 0x007EA960 at 0x007F9900 | strong under another name, 25 bytes, different |
| 0x008954A0 | `CGameScriptInterface::EntityFollowThing` | 274 | 0x00593666 at 0x0089550F; 0x0084B010 at 0x00895587 | under other names, 34 and 45 bytes, different |
| 0x008C0900 | `CCreatureAction_BriarRoseShotFarOutof::PerformAction` | 513 | 0x0042B1A6 at 0x008C0923 | strong, equal |
| 0x008C4FD0 | `CCreatureAction_ScorpionSummon::CreateBabies` | 722 | 0x0074D220 at 0x008C50B0 | strong, 116 bytes, different |
| 0x008C89D0 | `CCreatureAction_BanditKingThrowWeapons::PerformAction` | 595 | 0x0042B1A6 at 0x008C8ADD | strong, 29 bytes, different |
| 0x008F3020 | `CCreatureAction_DragonFlight::PerformAction` | 212 | 0x0042B1A6 at 0x008F3059 | strong, 29 bytes, different |
| 0x008F3100 | `CCreatureAction_DragonLandFireball::PerformAction` | 513 | 0x0042B1A6 at 0x008F3123 | strong, equal |

Every copy is pick-any and equal to its home now.

- **Is each lookup one function?** Each name has one home. Overloads in the three PDBs: the two `GetSubDef` none; `GetDef<CSoundThemeDef>` three (by index, by name 0x006B2660, by name and number 0x006B25E0), and 0x006B1D30 calls both named ones, each at its own home; `GetDef<CExpressionDef>` two (by name, by index); `GetDef<CCreatureGenerationFamilyDef>` one, in FableWin.pdb only.
- **The bodies have to be in sight:** with a declaration alone the compiler has to assume that the handle's address is kept, and the rows' own functions differ.
- **Not in the kit although the order lists them:** 0x008CCD70 (cured by a kit that landed since) and eight homes that are pick-any already and need no edit: 0x004196B2, 0x0042AF9E, 0x0042B312, 0x00593666, 0x006B25E0, 0x0074D220, 0x007EA960, 0x008CD0D0.

## 2. 0x007BED30 is `SetKnockDown`

- **Every reference in Fable.exe** (refs.py: calls, jumps, stored addresses): one, the call at 0x008C8C04 in 0x008C89D0. It is made on the component that the row has just looked up under interface 0x77, `TCI_SHOT_DEFINITION` of engine/ETCInterfaceType.h (bit test at 0x008C8BCF, search at 0x008C8BEA). A second hit of the search, at 0x0043FCE0, is no reference: those four bytes are the distance of the call at 0x0043FCDF to 0x00BFEA14.
- **What it does:** it stores its argument at +0x66, `KnockDown` of the class; 0x007BED70 `IsKnockDown` returns that byte.
- **Its neighbours** are bound to the same class already: 0x007BED40 `SetDecapitate` (+0x67), 0x007BED50 `SetCanBeDeflected` (+0x68), 0x007BED70 `IsKnockDown`. Ego_r.pdb has IsToDie, SetKnockDown, SetDecapitate, SetCanBeDeflected in this order, with the same distances.
- **Three PDBs:** Ego_r.pdb, FableWin.pdb and Ego_d.pdb, `?SetKnockDown@CTCShotDefinitionBase@NThingShot@@QAEX_N@Z`. FableWin.exe's version of the row (0x02A0A0F0) looks up `CTCShotDefinitionBase` there and calls `SetKnockDown`.
- `EnableNavigator` is virtual in both PDBs, another function.

In the same row slot 43 of the physics component is `SetInteractionFlags` (HEAD's local class had a made-up name for it), and `CTCBoss::SetNextWeapon` is expanded at 0x008C8B2A. That name is in FableWin.pdb (tc_boss.hpp line 66) and Ego_d.pdb.

## 3. What stays as at HEAD

0x0041E6D3 has 12 used and 6 unused copies that differ from their homes, all from HEAD, none touched: list iterators and `list::size`, the search of a map, `CCountedPointer<CTexture>`, the constructor of `CPixelFormat`. A finished text for them called a wrong destructor and is not used (the order lists it as open). C_NTEXT_7 edits the row again.

**Local classes with a shared header of the same name.** Counted against HEAD, 74 are gone, in twelve rows (a class counts if rebuild/include/engine has a header of its name):

| Row | Gone | Classes |
|---|---|---|
| 0x0042B1A6 | 2 | `CDefinitionManager`, `CWeaponDef` |
| 0x005C3180 | 10 | `CDefClassBase`, `CDefPointer`, `CDefinitionManager`, `CGameDefinitionManager`, `CIntelligentPointer`, `CTCBase`, `CTCInventoryWeapons`, `CThing`, `CThingBaseDef`, `CWeaponDef` |
| 0x006B1A20 | 3 | `CAtmosProcess`, `CGameTimeManager`, `CSoundThemeDef` |
| 0x006B1D30 | 1 | `CSoundThemeDef` |
| 0x006B1F30 | 17 | `C2DBoxI`, `CAIGameCameraBase`, `CAtmosProcess`, `CCamera`, `CDefPointer`, `CDefinitionManager`, `CGameDefinitionManager`, `CGlobalDef`, `CMainGameComponent`, `CRegion`, `CRightHandedSet`, `CSoundThemeDef`, `CThingBuilding`, `CThingFilter_None`, `CThingSearchTools`, `CWorld`, `CWorldMap` |
| 0x006EA5F0 | 7 | `CCombatManager`, `CDefClassBase`, `CDefPointeeBase`, `CTCCarrying`, `CThing`, `CThingCreatureBase`, `CWeaponDef` |
| 0x007F53B0 | 2 | `CSoundAtmospheresDef`, `CSoundThemeDef` |
| 0x007F98E0 | 4 | `CDefClassBase`, `CDefPointer`, `CTCTargetingBase`, `CTCTargetingSpirit` |
| 0x008954A0 | 7 | `CEventExpressionPerformedTo`, `CExpressionDef`, `CGameDefinitionManager`, `CGameScriptInterface`, `CScriptThing`, `CTCEntityEvents`, `CThingCreatureBase` |
| 0x008C4FD0 | 1 | `CCreatureGenerationFamilyDef` |
| 0x008C89D0 | 13 | `CCreatureActionBase`, `CCreatureAction_BanditKingThrowWeapons`, `CDefClassBase`, `CDefPointer`, `CDefinitionManager`, `CIntelligentPointer`, `CMeleeCombatAbilityDef`, `CTCCarrying`, `CTCPhysicsBase`, `CTCPhysicsNavigator`, `CThing`, `CThingCreatureBase`, `CWeaponDef` |
| 0x008F3020 | 7 | `CCombatActionBase`, `CCreatureAction_DragonFlight`, `CDefClassBase`, `CMeleeCombatAbilityDef`, `CThing`, `CThingCreatureBase`, `CWeaponDef` |

These stay as at HEAD:

| Row | What | Why |
|---|---|---|
| 0x0041E6D3 | 36 classes, among them `CWeaponDef` and `CObjectAugmentationsDef` | not tried; only the word `inline` changes in this row, in two places |
| 0x006B1F30 | `CRegionDef` | engine/CRegionDef.h has the reverb type as four bytes; with it the row needs a pointer cast. It would take one more switch in that header |
| 0x007F53B0 | `CTCSoundAtmosphere` | no shared header has it. Its declaration now follows the PDBs: `GetGain` pure, `TimeUntilNextUpdate` protected, `PDef` private |
| 0x006B1F30 | the group masks 0x800, 0x1000, 0x2000, 0x4000 as numbers | they are `NSoundDefines::EGainBits` of the three PDBs (GAIN_BITS_EFFECT_INSIDE and its three neighbours); no shared header has the enum. The names stand in the row's comment |
| 0x008C89D0 | `SetInteractionFlags(2)` | the same: `EPhysicsInteractionType`, PHYSICS_COLLIDE_LANDSCAPE |

## 4. Evidence

- **Before the build, on trial objects:** own functions equal in 16 of 16 rows. Call targets: 201 functions compared, 0 new differences. Class tables slot by slot: 8 tables, 20 slots, as in Fable.exe. New local classes: 0. Rows outside the kit that include a source of it: 0. Step 6b: 0 clashes.
- **With the new switches off, the 4 headers change no reader:** engine/CTCBoss.h 153 rows, engine/NThingShot_CTCShotDefinitionBase.h 171, engine/CAtmosProcess.h 10, engine/CSoundThemeDef.h 4, preprocessed text the same.
- **Marks that steer expansion:** those of 0x006EA5F0 and 0x008C89D0 are gone with their local classes. 0x0041E6D3 keeps its own, as at HEAD. The others are switches of shared headers that the homes have too.
- **Tests.** 14 rows have a new test that runs the row's own function from the row's object; none links without it. 0x005C770C keeps the one it has, which does the same. 0x0041E6D3 keeps its landed logic test, which holds a copy of the logic and is no evidence for the row; a second part now runs the row's own function through the head and the two cases that call the lookups, AUGMENT (hero allowed to use his weapons) and LOAD_WEAPON_DESC. Its other cases are run by no test; the function is compared byte for byte.
- **Error control of the 14 new tests** (on the trial objects): each conditional jump, store, field or number of a row's own function was made wrong once, 367 errors; the tests notice 345. The other 22 change nothing that these tests can see:
  - The release of a handle that is always empty or never the last one (14): 0x0042B1A6 +55 +5c +93 and 0x005C3180 +86 +8d (the row has just taken its own reference to the same definition), 0x008C0900 +1d8, 0x008C89D0 +1df, 0x008F3020 +a7 +ac +b6 +ba, 0x008F3100 +1d8 (the ability handle, which these rows leave empty), and the null stored into a handle that is not read again (0x0042B1A6 +5f, 0x005C3180 +90).
  - The search of a component (4): 0x006EA5F0 +a8, 0x008954A0 +9a +a1, 0x008C4FD0 +113 matter only when the thing's bit says that it has the component and its list does not have it.
  - Numbers with the same result (4): the constant and the sign bit of the division by 12 in 0x008C4FD0, +9d +a8 +15b +166, for every list that the test makes.
- **Error control of the second part of 0x0041E6D3** (head, AUGMENT, LOAD_WEAPON_DESC): 244 errors, 167 noticed. Of the other 77, 67 stand in the two places that ask whether the hero may use his weapons and in the code behind the answer no, which this test does not enter; 4 in the call of the front end without a game and in comparisons with other action types; 6 are a flag that only the code behind that no reads (2), a null parameter (1) and zeros written over a stack that was zero already (3).
- **The built objects against Fable.exe alone:** 16 of 16 rows equal, all bytes, the target of every relocation, exception tables, unwind blocks and strings, by two separate programs (logs/retail.tsv, logs/exe.txt).
- **Calls of the built objects:** 2,038 references, 0 wrong targets, 0 wrong values. Seven callees have a home row whose own name is still another one. Five of the seven names are in 0x0041E6D3 as at HEAD: 0x005B4EA8, 0x00429CFB, 0x0042D191, 0x00408360, 0x005F4519. For the last one the row's spelling is wrong too: the PDBs have `?AssignAbilitySwappingPC@CTCInventoryAbilities@@QAEXJKJPAVCComponent@NUISystem@@0@Z`; open. The other two calls have the PDB name: 0x005C30D3 in 0x005C770C, 0x007BED30 in 0x008C89D0.
- **Copies in the built objects:** 187 copies equal their home, 108 of them used; 18 differ, 12 of them used, all in 0x0041E6D3 as at HEAD, 0 new.
- **Pre-check, on the objects that it compiles from the kit:** passed, 5 tracker moves, all announced; 0 clashes of strong definitions; the link of the 16 objects gives no LNK2005 (HEAD's own give 11 lines); 16 tests pass (logs/kit_tests.log).
- **Access letters** of every name in the built objects against the PDBs (access_def.py): 16 of 16 objects read, 0 names with another letter.
- **The error controls ran on the trial objects,** not on the built ones. Compiled again on the base of this build, the trial objects are the same but for the time stamp.

## 5. Not checked

- The order of functions in a linked image.
- 0x008C89D0 with a king who has no carrying component: Fable.exe reads an unset pointer there, and so does this text.

## Used copies that call a name without a home (NONAME, `usedcopies.py`)

None in the rows of this kit.

## Copies that differ from their landed function at HEAD already

The kit changes none of these 18 copies. They come from classes in the rows that this kit does not touch; what they do differently was not run. 12 of them are used: a class table or a function of the same object refers to them, so they remain open work (last column). Nothing refers to the other 6.

| Copy | Landed function | Rows | Used (open work) in |
|---|---|---|---|
| `??$_M_find@VCCharString@@@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@J@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@J@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@J@std@@@3@@std@@ABEPAU?$_Rb_tree_node@U?$pair@$$CBVCCharString@@J@std@@@1@ABVCCharString@@@Z` | 0x0042B467 | 1: 0x0041E6D3 | 0x0041E6D3 |
| `??$_M_insert_dispatch@U?$_List_iterator@PAVCComponent@NUISystem@@U?$_Const_traits@PAVCComponent@NUISystem@@@std@@@std@@@?$list@PAVCComponent@NUISystem@@V?$allocator@PAVCComponent@NUISystem@@@std@@@std@@QAEXU?$_List_iterator@PAVCComponent@NUISystem@@U?$_Nonconst_traits@PAVCComponent@NUISystem@@@std@@@1@U?$_List_iterator@PAVCComponent@NUISystem@@U?$_Const_traits@PAVCComponent@NUISystem@@@std@@@1@1ABU__false_type@1@@Z` | 0x0042B4C3 | 1: 0x0041E6D3 | 0x0041E6D3 |
| `??0?$CCountedPointer@VCTexture@@@@QAE@PAVCTexture@@@Z` | 0x0041C030 | 1: 0x0041E6D3 | 0x0041E6D3 |
| `??0CPixelFormat@@QAE@JJJJ@Z` | 0x0041C850 | 1: 0x0041E6D3 | 0x0041E6D3 |
| `??1?$CCountedPointer@VCTexture@@@@QAE@XZ` | 0x0041BC90 | 1: 0x0041E6D3 | none |
| `??9_List_iterator_base@std@@QBE_NABU01@@Z` | 0x0041C7C0 | 1: 0x0041E6D3 | 0x0041E6D3 |
| `??A?$map@KVCUIState@NUISystem@@U?$less@K@std@@V?$allocator@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@4@@std@@QAEAAVCUIState@NUISystem@@ABK@Z` | 0x0042D5B1 | 1: 0x0041E6D3 | 0x0041E6D3 |
| `??R?$less@VCCharString@@@std@@QBE_NABVCCharString@@0@Z` | 0x0042AAB3 | 1: 0x0041E6D3 | none |
| `??_GCTexture@@QAEPAXI@Z` | 0x0041BB00 | 1: 0x0041E6D3 | none |
| `?DeleteData@?$CCountedPointer@VCTexture@@@@SIXPAX@Z` | 0x0041BD80 | 1: 0x0041E6D3 | 0x0041E6D3 |
| `?HasTC@CThing@@QBE_NW4ETCInterfaceType@@@Z` | 0x004118C0 | 1: 0x0041E6D3 | none |
| `?LowerBound@?$CVectorMap@W4ETCInterfaceType@@PAVCTCBase@@V?$CKeyPairCompareLess@W4ETCInterfaceType@@PAVCTCBase@@@@@@QAEPAU?$pair@W4ETCInterfaceType@@PAVCTCBase@@@std@@ABW4ETCInterfaceType@@@Z` | 0x0040F020 | 1: 0x0041E6D3 | 0x0041E6D3 |
| `?ReleaseData@?$CCountedPointer@VCTexture@@@@QAEXXZ` | 0x0041BB30 | 1: 0x0041E6D3 | 0x0041E6D3 |
| `?_M_decr@_List_iterator_base@std@@QAEXXZ` | 0x0041C7B0 | 1: 0x0041E6D3 | none |
| `?_M_incr@_List_iterator_base@std@@QAEXXZ` | 0x0041C7A0 | 1: 0x0041E6D3 | none |
| `?size@?$list@JV?$allocator@J@std@@@std@@QBEIXZ` | 0x0042B677 | 1: 0x0041E6D3 | 0x0041E6D3 |
| `?size@?$list@PAVCActionParam@NUISystem@@V?$allocator@PAVCActionParam@NUISystem@@@std@@@std@@QBEIXZ` | 0x0042B636 | 1: 0x0041E6D3 | 0x0041E6D3 |
| `?size@?$list@PAVCList@NUISystem@@V?$allocator@PAVCList@NUISystem@@@std@@@std@@QBEIXZ` | 0x0042B707 | 1: 0x0041E6D3 | 0x0041E6D3 |

## Landing
- Queue subject: `land: 16 rows use the shared body of the definition lookups they call (C_GETSUBDEF_3)`
- Body: `Their own copies of GetSubDef<CWeaponDef>, GetDef<CSoundThemeDef> and four more had other bytes than the homes or were strong. The shot component's SetKnockDown gets its name in 0x008C89D0. No own function changes a byte.`
