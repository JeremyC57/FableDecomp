# C_ACTION_9: 12 class tables of the creature actions get their whole list of functions, eighth part

Account C link-first kit, from A's list of wrong and short class tables (group ACTION). No function changes: every row's own bytes are Fable.exe's before and after.

## 1. What changes

22 rows. 10 functions take another name; the others keep theirs and only call by better names. Shared headers: 3 edited, 3 new; see below.

**Own names.** The names are shortened (no `class`, no allocator); the exact spellings are in logs/C_ACTION_9.tsv.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x00842370 | `CCreatureAction_AlertAllNearbyToThing::CCreatureAction_AlertAllNearbyToThing(CThingCrea...` | `CCreatureAction_AlertAllNearbyToThing::CCreatureAction_AlertAllNearbyToThing(CThingAICreature &, long, CThing const &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00842570 | `CCreatureAction_PlayAnimation::CCreatureAction_PlayAnimation(CThingCreatureBase *, CAni...` | `CCreatureAction_PlayAnimation::CCreatureAction_PlayAnimation(CThingCreatureBase &, CAnimationEntry const &, CSoundPair const &, bool, bool, bool, long, long)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00842740 | `CCreatureAction_PlayIntoLoopOutOfAnimation::CCreatureAction_PlayIntoLoopOutOfAnimation(...` | `CCreatureAction_PlayIntoLoopOutOfAnimation::CCreatureAction_PlayIntoLoopOutOfAnimation(CThingCreatureBase &, CCharString const &, CCharString const &, CCharString cons...` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00842960 | `CCreatureAction_PlayIntoLoopOutOfAnimation::CCreatureAction_PlayIntoLoopOutOfAnimation(...` | `CCreatureAction_PlayIntoLoopOutOfAnimation::CCreatureAction_PlayIntoLoopOutOfAnimation(CThingCreatureBase &, CCharString const &, bool, long, long)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00843790 | `CCreatureAction_DowseFire::CCreatureAction_DowseFire(CThingAICreature *, CThingBuilding...` | `CCreatureAction_DowseFire::CCreatureAction_DowseFire(CThingAICreature &, CThingBuilding &, unsigned long)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008D5200 | `CCreatureAction_FireMissileTest::CCreatureAction_FireMissileTest(CThingCreatureBase *, ...` | `CCreatureAction_FireMissileTest::CCreatureAction_FireMissileTest(CThingCreatureBase &, CThing const &, long, CAnimationEntry const &, float, long, long)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008D5280 | `CCreatureAction_FireMissileTest::CCreatureAction_FireMissileTest(CThingCreatureBase *, ...` | `CCreatureAction_FireMissileTest::CCreatureAction_FireMissileTest(CThingCreatureBase &, long, CAnimationEntry const &, float, long, long)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00915890 | `bool CAIStateGroup_MoveGoodsBase::FetchGoods(CIntelligentPointer<CThing>, float, CLongV...` | `bool CAIStateGroup_MoveGoodsBase::FetchGoods(CIntelligentPointer<CThing>, float, std::vector<CCharString const *>, CAIStateGroupBase::CAIFilterBase const &, CThing con...` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00916590 | `CCreatureAction_PickUpGoods::CCreatureAction_PickUpGoods(CThingCreatureBase *, CThing *...` | `CCreatureAction_PickUpGoods::CCreatureAction_PickUpGoods(CThingCreatureBase &, CThing &, CCharString const &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00916A50 | `bool CAIFilterBase::Get(void)` | `bool CAIStateGroupBase::CAIFilterBase::operator()(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |

**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe (calls to the rows above not repeated):

| Target | Name | Rows |
|---|---|---|
| 0x00662FA0 | `CAnimationEntry const * CThingCreatureBase::GetRandomLoadedAnimFromName(CCharString const &, bool) const` | 0x0097FA00 |
| 0x006924B0 | `CAnimationEntry const & CCreatureActionBase::GetRandomAnimFromName(CThingCreatureBase const &, CCharString const &)` | 12 rows |
| 0x00693B30 | `CCreatureActionBase::CCreatureActionBase(CThingCreatureBase &, float, float, CAnimationEntry const &, CSoundPair cons...` | 15 rows |
| 0x00915B60 | `bool CAIStateGroup_MoveGoodsBase::PlaceGoods(CIntelligentPointer<CThing>, float, std::vector<CCharString const *>, CA...` | 0x00917130 |
| 0x00916CE0 | `std::vector<CCharString const *>::vector<CCharString const *>(std::vector<CCharString const *> const &)` | 0x00917130 |
| 0x00916D50 | `void std::vector<CCharString const *>::_M_insert_overflow(CCharString const **, CCharString const *const &, std::__tr...` | 0x00917130 |
| 0x00916EF0 | `void std::vector<CCharString const *>::push_back(CCharString const *const &)` | 0x00917130 |
| 0x00980770 | `EAIActionReturn CAIStateGroupBase::AIAction_MoveToPossiblyBlockedObjectAndFace(CIntelligentPointer<CThing>, long &, f...` | 0x00915890 |
| 0x0123E7E0 | `const CIntelligentPointer<CThingAICreature>::`vftable'` | 0x00843790 |
| 0x01244344 | `const CIntelligentPointer<CThingBuilding>::`vftable'` | 0x00843790 |

**Not a plain rename.** The rows below wrote class tables that were too short or named functions that no landed row has: the local class, or the shared header, left out functions that Fable.exe has in the table. A call through a missing slot would read the bytes behind the table. The kit has 22 rows: the constructors, copy functions (`Clone`) and other rows that hold one of the 12 tables, and the homes of functions that stand in them under a wrong name.

**Tables, slots before and after.** The length was read in Fable.exe, up to the next word that is no code address. An action of CCreatureActionBase has 70 slots, one of CCombatActionBase 81 or more. "Wrong slots" are the ones whose function has no home under the name in the table, or another home than Fable.exe's.

| Table | Class | Slots in Fable.exe | Slots at HEAD | Wrong slots at HEAD | Slots now | Rows |
|---|---|---|---|---|---|---|
| 0x012736A4 | CCreatureAction_AlertAllNearbyToThing | 70 | 1 | 1 | 70 | 0x00842370 |
| 0x01273A0C | CCreatureAction_PlayAnimation | 70 | 1 | 1 | 70 | 0x008424F0 0x00842570 |
| 0x01273B2C | CCreatureAction_PlayIntoLoopOutOfAnimation | 70 | 1 | 0, 1 | 70 | 0x00842740 0x008427E0 0x008428B0 0x00842960 |
| 0x01273FCC | CCreatureAction_ShopkeeperGetOut | 70 | 1 | 1 | 70 | 0x00842C70 |
| 0x0127473C | CCreatureAction_Drink | 70 | 1 | 1 | 70 | 0x00843510 |
| 0x01274D0C | CCreatureAction_DowseFire | 70 | 1 | 1 | 70 | 0x00843790 |
| 0x01276E24 | CCreatureAction_BeStunned | 70 | 1 | 1 | 70 | 0x00865940 |
| 0x01277B74 | CCreatureAction_StabbedToDeath | 70 | 1 | 1 | 70 | 0x0087E7A0 |
| 0x01285544 | CCreatureAction_FireMissileTest | 70 | 1 | 1 | 70 | 0x008D5200 0x008D5280 |
| 0x01287FC4 | CCreatureAction_Die | 70 | 1 | 1 | 70 | 0x008ED650 |
| 0x0128FBF4 | CCreatureAction_PickUpGoods | 70 | 1 | 1 | 70 | 0x00916590 |
| 0x01292BC4 | CCreatureAction_GetItemOutOfPocket | 70 | 1 | 1 | 70 | 0x00945410 |

**Renamed homes.** 10 functions stand in these tables, or are called from the rows, under a wrong or made-up name. All new names are in the PDBs. The line of 0x00916A50 in descriptive_names.tsv, for its old guessed name, goes (DESCRIPTIVE.tsv).

| Row | Name before | Name now |
|---|---|---|
| 0x00842370 | `??0CCreatureAction_AlertAllNearbyToThing@@QAE@PAVCThingCreatureBase@@JJ@Z` | `??0CCreatureAction_AlertAllNearbyToThing@@QAE@AAVCThingAICreature@@JABVCThing@@@Z` |
| 0x00842570 | `??0CCreatureAction_PlayAnimation@@QAE@PAVCThingCreatureBase@@PAVCAnimationEntry@@ABVCSoundPair@@_N33JJ@Z` | `??0CCreatureAction_PlayAnimation@@QAE@AAVCThingCreatureBase@@ABVCAnimationEntry@@ABVCSoundPair@@_N33JJ@Z` |
| 0x00842740 | `??0CCreatureAction_PlayIntoLoopOutOfAnimation@@QAE@PAVCThingCreatureBase@@ABVCCharString@@11J_NJJ@Z` | `??0CCreatureAction_PlayIntoLoopOutOfAnimation@@QAE@AAVCThingCreatureBase@@ABVCCharString@@11J_NJJ@Z` |
| 0x00842960 | `??0CCreatureAction_PlayIntoLoopOutOfAnimation@@QAE@PAVCThingCreatureBase@@ABVCCharString@@_NJJ@Z` | `??0CCreatureAction_PlayIntoLoopOutOfAnimation@@AAE@AAVCThingCreatureBase@@ABVCCharString@@_NJJ@Z` |
| 0x00843790 | `??0CCreatureAction_DowseFire@@QAE@PAVCThingAICreature@@PAVCThingBuilding@@K@Z` | `??0CCreatureAction_DowseFire@@QAE@AAVCThingAICreature@@AAVCThingBuilding@@K@Z` |
| 0x008D5200 | `??0CCreatureAction_FireMissileTest@@QAE@PAVCThingCreatureBase@@PBVCThing@@JPAVCAnimationEntry@@MJJ@Z` | `??0CCreatureAction_FireMissileTest@@QAE@AAVCThingCreatureBase@@ABVCThing@@JABVCAnimationEntry@@MJJ@Z` |
| 0x008D5280 | `??0CCreatureAction_FireMissileTest@@QAE@PAVCThingCreatureBase@@JPAVCAnimationEntry@@MJJ@Z` | `??0CCreatureAction_FireMissileTest@@QAE@AAVCThingCreatureBase@@JABVCAnimationEntry@@MJJ@Z` |
| 0x00915890 | `?FetchGoods@CAIStateGroup_MoveGoodsBase@@QAE_NV?$CIntelligentPointer@VCThing@@@@MUCLongVector@@PAUCAIFilterBase@@PAVCThing@@@Z` | `?FetchGoods@CAIStateGroup_MoveGoodsBase@@IAE_NV?$CIntelligentPointer@VCThing@@@@MV?$vector@PBVCCharString@@V?$allocator@PBVCCharString@@@std@@@std@@ABVCAIFilterBase@CAIStateGroupBase@@PBVCThing@@@Z` |
| 0x00916590 | `??0CCreatureAction_PickUpGoods@@QAE@PAVCThingCreatureBase@@PAVCThing@@ABVCCharString@@@Z` | `??0CCreatureAction_PickUpGoods@@QAE@AAVCThingCreatureBase@@AAVCThing@@ABVCCharString@@@Z` |
| 0x00916A50 | `?Get@CAIFilterBase@@QAE_NXZ` | `??RCAIFilterBase@CAIStateGroupBase@@UBE_NXZ` |

**Local classes replaced by shared headers.** These rows wrote their own copies of classes that have a shared header, or that more than one row needs. A small unused function in some files makes the compiler write a copy of a constructor that is inline in the class.

| Row | Local classes at HEAD that are gone | Local classes that stay |
|---|---|---|
| 0x00842370 | CCharString CCreatureActionBase CCreatureAction_AlertAllNearbyToThing CSoundPair | none |
| 0x008424F0 | CCreatureActionBase CCreatureAction_PlayAnimation CSoundPair | none |
| 0x00842570 | CCreatureActionBase CCreatureAction_PlayAnimation CSoundPair | none |
| 0x00842740 | CCharString CCreatureActionBase CCreatureAction_PlayIntoLoopOutOfAnimation CSoundPair | none |
| 0x008427E0 | CCharString CCreatureActionBase CCreatureAction_PlayIntoLoopOutOfAnimation CMainGameComponent CSoundPair CThingCreatureBase CWorld | none |
| 0x008428B0 | CCharString CCreatureActionBase CCreatureAction_PlayIntoLoopOutOfAnimation CSoundPair CThingCreatureBase | none |
| 0x00842960 | CCharString CCreatureActionBase CCreatureAction_PlayIntoLoopOutOfAnimation CSoundPair | none |
| 0x00842C70 | CCharString CCreatureActionBase CCreatureAction_ShopkeeperGetOut CRightHandedSet CSoundPair | none |
| 0x00843510 | CBaseIntelligentPointer CCharString CCreatureActionBase CCreatureAction_Drink CIntelligentPointer CSoundPair | none |
| 0x00843790 | CCharString CCreatureActionBase CCreatureAction_DowseFire CIntelligentPointerAICreature CIntelligentPointerBuilding CSoundPair | none |
| 0x00865940 | CCharString CCreatureActionBase CCreatureAction_BeStunned CSoundPair | none |
| 0x0087E7A0 | CCreatureActionBase CCreatureAction_StabbedToDeath CSoundPair CThingCreatureBase | none |
| 0x008D5200 | CBaseIntelligentPointer CCreatureActionBase CCreatureAction_FireMissileTest CIntelligentPointer CSoundPair | none |
| 0x008D5280 | CBaseIntelligentPointer CCreatureActionBase CCreatureAction_FireMissileTest CIntelligentPointer CSoundPair | none |
| 0x008ED650 | CCreatureActionBase CCreatureAction_Die CSoundPair CThingCreatureBase | none |
| 0x00915890 | CAIBrain CAIStateGroupBase CAIStateGroup_MoveGoodsBase CCreatureActionBase CCreatureAction_FetchGoods CLongVector CTCCrateStack CTCUserActionPointBase CThingCreatureBase | none |
| 0x00916590 | CBaseIntelligentPointer CCreatureActionBase CCreatureAction_PickUpGoods CIntelligentPointer CSoundPair | none |
| 0x00916A50 | CAIFilterBase | none |
| 0x00917130 | CAIStateGroup_MoveGoodsBase __true_type vector | CAIBrain CAIStateGroup_ThrowLogsOnFire CTCCarrying CThingCreature |
| 0x00945410 | CCharString CCreatureActionBase CCreatureAction_GetItemOutOfPocket CSoundPair | none |
| 0x0097FA00 | CThingAICreature | CAIBrain CAIStateGroupBase CCreatureActionBase CCreatureAction_PlayAnimation CSoundPair CTCLook CWorld |

**New headers** (one class each, used by more than one row):

- engine/CCreatureAction_AlertAllNearbyToThing.h
- engine/CCreatureAction_BeStunned.h
- engine/CCreatureAction_FireMissileTest.h

**Edited headers and new switches** (off by default, no change for a row that does not set them):

| Header | Switch | What it does | Rows that set it |
|---|---|---|---|
| engine/CCreatureAction_DowseFire.h | FABLE_RETAIL_CCREATUREACTION_DOWSEFIRE_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x00843790 |
| engine/CCreatureAction_Drink.h | FABLE_RETAIL_CCREATUREACTION_DRINK_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x00843510 |
| engine/CCreatureAction_PickUpGoods.h | FABLE_RETAIL_CCREATUREACTION_PICKUPGOODS_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x00915890 0x00916590 |
| engine/CCreatureAction_PickUpGoods.h | FABLE_RETAIL_CCREATUREACTION_PICKUPGOODS_TYPED_MEMBERS | the members with the types of Ego_r.pdb in place of byte arrays | 0x00915890 0x00916590 |

**Right name against the old home name.** The rows call the constructor of CCreatureActionBase 0x00693B30 by its PDB name `??0CCreatureActionBase@@QAE@AAVCThingCreatureBase@@MMABVCAnimationEntry@@ABVCSoundPair@@JJ@Z`, as at HEAD. The home still has an old name; C_SIG_3 gives it this one.

**Five rows that are not creature actions.** 0x00843C10, 0x0097FA00 and 0x00915890 call constructors that get their PDB names here, by old names; they use the PDB names now. 0x00915890 takes the classes from the shared headers. 0x0097FA00 takes CThingAICreature from its header and keeps its other local classes; 0x00843C10 keeps its local classes, of which one constructor gets the right parameter types. Neither of these two rows writes a class table. 0x00915890 (CAIStateGroup_MoveGoodsBase::FetchGoods) gets its own PDB name too, and 0x00917130 calls it, so it is in the kit as well. 0x00917130 writes the table 0x0128FD20 of the nested class CAIStateGroupBase::CAIFilterBase; its one function, 0x00916A50, had the made-up name `?Get@CAIFilterBase@@QAE_NXZ` and is `operator()` (Ego_r.pdb and FableWin.pdb).

**Tests.** No test changes. Every row's test was run with the new text and passes.

**Comments.** Comment lines in the rows of the kit that described the old local class, or said that the rest of the table is missing, are corrected.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse; better in 0x00842370, 0x008424F0, 0x00842570, 0x00842740, 0x008427E0, 0x008428B0, 0x00842960, 0x00842C70, 0x00843510, 0x00843790, 0x00865940, 0x0087E7A0, 0x008D5200, 0x008D5280, 0x008ED650, 0x00916590, 0x00917130, 0x00945410.
- No used copy in the kit's objects differs from its home.

## 3. Open work

- Called by the right name here, while the row of the home still has another name: 0x00693B30, 0x00916EF0.
- Rows outside the kit that still call one of these functions by another name (target: rows): 0x006924B0: 21 rows; 0x00693B30: 0x007EB2D0, 0x007EE7E0, 0x008430B0, 0x00843840, 0x008438C0, 0x00860060, 0x008C7FD0; 0x00916D50: 0x00916EF0; 0x0123E7E0: 15 rows; 0x01244344: 0x00830360, 0x00831F80, 0x009432C0, 0x0094C7E0, 0x0094C850, 0x0094D020, 0x00967650.
- The other tables of the group ACTION are in C_ACTION_1 to C_ACTION_10, C_NYMPH_1, C_KRAKEN_1, C_SUMMONER_1 and in the kits of the other builders.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 22.
- Behaviour tests (`logs/kit_tests.log`): 22 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 22 rows pass, 0 stop.
- Call targets (step 4c): C_ACTION_9: 225 references, 0 BAD, 0 BAD VALUE, 21 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
- Row data (step 4d): C_ACTION_9: 22 rows read, 12 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 22 row objects, 0 clashes; 15 new self names, 0 identical pick-any copies elsewhere, 0 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 0; NONAME lines 0.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_ACTION_9 renamed homes 15 call sites 33 groups to look at 1 (read by hand: 0x00842E40 has no entry in the census; its landed text calls 0x00842570 by the name of this kit).
- Local classes (`local_models.py`): 22 sources, 0 new models, OK.
- Access letters against the PDBs (`access.py`): 314 names, 0 wrong. Names against the PDBs (`pdb_sig_check.py`): 1 name differs, `push_back` 0x00916EF0. The PDBs give its parameter as `const CCharString*&&`, a form that VC7.1 does not have (the PDB builds use another STL); STLport 4.6 has `const T&`.
- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): passed on this build (`logs/precheck.log`, last line).
- **Selection change (step 7d).** No home changes.
- Full gate, all steps, on this stage: GATES_PASS on 3e1b21ce1b (`logs/land_check.log`).

## Landing

- Queue subject: land: 12 creature-action class tables have their whole list of functions
- Body: The constructors and copy functions of these creature actions wrote class tables that were too short or named functions without a home. The shared action headers now declare the whole list, and every row that holds one of the tables uses them. 10 functions of the tables get their real names. No function changes.
