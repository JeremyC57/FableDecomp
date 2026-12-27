# C_ACTION_11: 13 class tables of the creature actions get their whole list of functions: Kraken tentacle, Summoner and SitDown actions

Account C link-first kit, from A's list of wrong and short class tables (group ACTION). No function changes: every row's own bytes are Fable.exe's before and after.

## 1. What changes

26 rows. 6 functions take another name; the others keep theirs and only call by better names. Shared headers: 8 edited, 4 new; see below.

**Own names.** The names are shortened (no `class`, no allocator); the exact spellings are in logs/C_ACTION_11.tsv.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x008AB9D0 | `CCreatureAction_SitDown::CCreatureAction_SitDown(CThingCreatureBase *, CAnimationEntry ...` | `CCreatureAction_SitDown::CCreatureAction_SitDown(CThingCreatureBase &, CAnimationEntry const &, CCountedPointer<NCreatureMode::CModeSitBase>)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008ABAA0 | `CPhysicsMeshInfo_Derived_008abaa0::~CPhysicsMeshInfo_Derived_008abaa0(void)` | `CCreatureAction_SitDown::~CCreatureAction_SitDown(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008AC330 | `void * SPairCPhysicsMeshInfoCountedPointer_008ac330::`scalar deleting dtor'(unsigned int)` | `void * CCreatureAction_SitDown::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008CC4C0 | `void * CCreatureAction_SummonerUnsheatheStrike_scalar_deleting_destructor(CCreatureActi...` | `void * CCreatureAction_SummonerUnsheatheStrike::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008CC4E0 | `void * CCreatureAction_SummonerSheatheWeapon_scalar_deleting_destructor(CCreatureAction...` | `void * CCreatureAction_SummonerSheatheWeapon::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008CFAE0 | `void * CCreatureAction_TentacleStrikeLoop_scalar_deleting_destructor(CCreatureAction_Te...` | `void * CCreatureAction_TentacleStrikeLoop::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |

**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe (calls to the rows above not repeated):

| Target | Name | Rows |
|---|---|---|
| 0x00693B30 | `CCreatureActionBase::CCreatureActionBase(CThingCreatureBase &, float, float, CAnimationEntry const &, CSoundPair cons...` | 0x008AB9D0 |
| 0x00693EF0 | `CCreatureActionBase::~CCreatureActionBase(void)` | 0x008ABAA0 |
| 0x00857F30 | `CCombatActionBase::CCombatActionBase(CThingCreatureBase &, CThing &, long, CSoundPair const &)` | 0x008CBD90 |

**Not a plain rename.** The rows below wrote class tables that were too short or named functions that no landed row has: the local class, or the shared header, left out functions that Fable.exe has in the table. A call through a missing slot would read the bytes behind the table. The kit has 26 rows: the constructors, copy functions (`Clone`) and other rows that hold one of the 13 tables, and the homes of functions that stand in them under a wrong name.

**Tables, slots before and after.** The length was read in Fable.exe, up to the next word that is no code address. An action of CCreatureActionBase has 70 slots, one of CCombatActionBase 81 or more. "Wrong slots" are the ones whose function has no home under the name in the table, or another home than Fable.exe's.

| Table | Class | Slots in Fable.exe | Slots at HEAD | Wrong slots at HEAD | Slots now | Rows |
|---|---|---|---|---|---|---|
| 0x012781FC | CCreatureAction_SitDown | 70 | 1, 2 | 1, 2 | 70 | 0x008AB9D0 0x008ABAA0 0x008AC330 0x008AE2A0 |
| 0x01282CEC | CCreatureAction_SheatheWeapons | 81 | 1 | 0 | 81 | 0x008CBF00 0x008CC370 0x008CC4E0 |
| 0x01282F8C | CCreatureAction_SummonerSummonOutOf | 81 | 1 | 1 | 81 | 0x008CBD50 |
| 0x012830EC | CCreatureAction_SummonerLightningOrbInto | 81 | 1 | 1 | 81 | 0x008CBD90 |
| 0x012834C4 | CCreatureAction_SummonerUnsheatheStrike | 81 | 1 | 1 | 81 | 0x008CBEE0 0x008CC4C0 |
| 0x0128360C | CCreatureAction_SummonerSheatheWeapon | 81 | 1 | 1 | 81 | 0x008CBF00 0x008CC370 0x008CC4E0 |
| 0x01284DAC | CCreatureAction_TentacleIdle | 81 | 1, 2, 3 | 1, 2, 3 | 81 | 0x008CF610 0x008CF920 0x009250F0 |
| 0x01284EF4 | CCreatureAction_TentacleStrikeLoop | 81 | 1, 3 | 1, 3 | 81 | 0x008CF700 0x008CF990 0x008CFAE0 |
| 0x0128503C | CCreatureAction_TentacleStrikeOutOf | 81 | 1, 3 | 1, 3 | 81 | 0x008CF7D0 0x008CFA10 |
| 0x01285184 | CCreatureAction_TentacleStrikeGetHit | 81 | 1 | 1 | 81 | 0x008CF8F0 |
| 0x01287174 | CCreatureAction_SummonerDead | 81 | 1, 2 | 1, 2 | 81 | 0x008DFEF0 0x008E4B80 |
| 0x01290304 | CCreatureAction_TentacleRise | 81 | 1, 2 | 1, 2 | 81 | 0x00925170 0x00925250 |
| 0x0129044C | CCreatureAction_TentacleStrikeInto | 81 | 1, 2 | 1, 2 | 81 | 0x009251E0 0x009252C0 |

**Renamed homes.** 6 functions stand in these tables, or are called from the rows, under a wrong or made-up name. All new names are in the PDBs.

| Row | Name before | Name now |
|---|---|---|
| 0x008CFAE0 | `?CCreatureAction_TentacleStrikeLoop_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_TentacleStrikeLoop@@HI@Z` | `??_GCCreatureAction_TentacleStrikeLoop@@UAEPAXI@Z` |
| 0x008CC4C0 | `?CCreatureAction_SummonerUnsheatheStrike_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_SummonerUnsheatheStrike@@HI@Z` | `??_GCCreatureAction_SummonerUnsheatheStrike@@UAEPAXI@Z` |
| 0x008CC4E0 | `?CCreatureAction_SummonerSheatheWeapon_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_SummonerSheatheWeapon@@HI@Z` | `??_GCCreatureAction_SummonerSheatheWeapon@@UAEPAXI@Z` |
| 0x008AC330 | `??_GSPairCPhysicsMeshInfoCountedPointer_008ac330@@QAEPAXI@Z` | `??_GCCreatureAction_SitDown@@UAEPAXI@Z` |
| 0x008ABAA0 | `??1CPhysicsMeshInfo_Derived_008abaa0@@QAE@XZ` | `??1CCreatureAction_SitDown@@UAE@XZ` |
| 0x008AB9D0 | `??0CCreatureAction_SitDown@@QAE@PAVCThingCreatureBase@@PAVCAnimationEntry@@UCCountedPointer_CModeSitBase@@@Z` | `??0CCreatureAction_SitDown@@QAE@AAVCThingCreatureBase@@ABVCAnimationEntry@@V?$CCountedPointer@VCModeSitBase@NCreatureMode@@@@@Z` |

**Deleting destructors.** 4 homes of slot 0 had a made-up name and a hand-written body. The compiler writes this function beside the class table, and the file of another row of the class, mostly the constructor's, emits it now byte for byte as in Fable.exe. So each of these rows is a thin row of that file, without code of its own: 0x008AC330 0x008CC4C0 0x008CC4E0 0x008CFAE0. The gate does not ask a HOME_CHANGE line for a deleting destructor.

**Local classes replaced by shared headers.** These rows wrote their own copies of classes that have a shared header, or that more than one row needs. A small unused function in some files makes the compiler write a copy of a constructor that is inline in the class.

| Row | Local classes at HEAD that are gone | Local classes that stay |
|---|---|---|
| 0x008AB9D0 | CCountedPointer_CModeSitBase CCreatureActionBase CCreatureAction_SitDown CSoundPair SCountBlock | none |
| 0x008ABAA0 | CCountedPointer CPhysicsMeshInfo CPhysicsMeshInfo_Derived_008abaa0 SCountBlock | none |
| 0x008AC330 | CCountedPointer CCreatureActionBase SCountBlock SPairCPhysicsMeshInfoCountedPointer_008ac330 | none |
| 0x008AE2A0 | CCountedPointer CCreatureActionBase CCreatureAction_SitDown | none |
| 0x008CBD50 | CCombatActionBase CCreatureAction_SummonerSummonOutOf CSoundPair | none |
| 0x008CBD90 | CCombatActionBase CCreatureAction_SummonerLightningOrbInto CSoundPair | none |
| 0x008CBEE0 | CCreatureAction_SummonerUnsheatheStrike CCreatureAction_UnsheatheWeapons | none |
| 0x008CBF00 | CCombatActionBase CCreatureAction_SheatheWeaponsBase CCreatureAction_SummonerSheatheWeapon CSoundPair | none |
| 0x008CC370 | CCombatActionBase CCreatureAction_SheatheWeapons CSoundPair | none |
| 0x008CC4C0 | CCombatActionBase CCreatureAction_SummonerUnsheatheStrike | none |
| 0x008CC4E0 | CCombatActionBase CCreatureAction_SummonerSheatheWeapon | none |
| 0x008CF610 | CCombatActionBase CCreatureAction_TentacleIdle CCreatureAction_TentacleRise CSoundPair CTCCreatureModeManager CTCInterface9 CThingCreatureBase | none |
| 0x008CF700 | CCombatActionBase CCreatureAction_TentacleStrikeInto CCreatureAction_TentacleStrikeLoop CSoundPair CTCCreatureModeManager CThingCreatureBase | CTCKrakenTentacle |
| 0x008CF7D0 | CBaseIntelligentPointer CCombatActionBase CCreatureAction_TentacleStrikeLoop CCreatureAction_TentacleStrikeOutOf CDefPointer CIntelligentPointer CKrakenTentacleDef CMainGameComponent CSoundPair CTCKrakenTentacle CThing CThingCreatureBase CWorld | none |
| 0x008CF8F0 | CCombatActionBase CCreatureAction_TentacleStrikeGetHit | none |
| 0x008CF920 | CCombatActionBase CCreatureAction_TentacleIdle CSoundPair | none |
| 0x008CF990 | CCombatActionBase CCreatureAction_TentacleStrikeLoop CSoundPair | none |
| 0x008CFA10 | CCombatActionBase CCreatureAction_TentacleStrikeOutOf CSoundPair | none |
| 0x008CFAE0 | CCombatActionBase CCreatureAction_TentacleStrikeLoop | none |
| 0x008DFEF0 | CCombatActionBase CCreatureActionBase CCreatureAction_SummonerDead CSoundPair CThingCreatureBase | CModeBase CModeSummonerDie |
| 0x008E4B80 | CCombatActionBase CCreatureAction_SummonerDead CSoundPair | none |
| 0x009250F0 | CCombatActionBase CCreatureActionBase CCreatureAction_TentacleIdle CSoundPair | CAIBrain CAIStateGroup_KrakenTentacleIdle |
| 0x00925170 | CCombatActionBase CCreatureActionBase CCreatureAction_TentacleRise CSoundPair | CAIBrain CAIStateGroup_KrakenTentacleRise |
| 0x009251E0 | CCombatActionBase CCreatureActionBase CCreatureAction_TentacleStrikeInto CSoundPair | CAIBrain CAIStateGroup_KrakenTentacleAttack |
| 0x00925250 | CCombatActionBase CCreatureAction_TentacleRise CSoundPair | none |
| 0x009252C0 | CCombatActionBase CCreatureAction_TentacleStrikeInto CSoundPair | none |

**Eight homes change from strong to pick-any (HOME_CHANGE.tsv), on account A's list since 2026-12-25 15:55 UTC:**

| Address | Function | Its object in FableWin.pdb | Object of the class's own functions | Expanded in |
|---|---|---|---|---|
| 0x00925250 | constructor of CCreatureAction_TentacleRise | ai_state_group_kraken_attack | combat_action_kraken_tentacle | 0x00925170 |
| 0x009252C0 | constructor of CCreatureAction_TentacleStrikeInto | ai_state_group_kraken_attack | combat_action_kraken_tentacle | 0x009251E0 |
| 0x008E4B80 | constructor of CCreatureAction_SummonerDead | creature_modes | combat_action_summoner | 0x008DFEF0 |
| 0x008CC370 | constructor of CCreatureAction_SheatheWeapons | combat_action_summoner (both PDBs) | combat_action | 0x008CBF00 |
| 0x008CF920 | constructor of CCreatureAction_TentacleIdle | combat_action_kraken_tentacle | the same | 0x009250F0, another source file |
| 0x008ABAA0 | destructor of CCreatureAction_SitDown | attribute 0x107 (made by the compiler) in both PDBs | | |
| 0x008CF990 | constructor of CCreatureAction_TentacleStrikeLoop | combat_action_kraken_tentacle | the same | 0x008CF700 |
| 0x008CFA10 | constructor of CCreatureAction_TentacleStrikeOutOf | combat_action_kraken_tentacle | the same | 0x008CF7D0 |

The first four stand in the object of the code that uses them, so they were written in the class. For 0x008CF920 the constructor and the class's own functions are in the same object, so its proof is the expansion in 0x009250F0 alone, a function of another source file. For 0x008CF990 and 0x008CFA10 the proof is the order in Fable.exe: the file's own functions are 0x008CF2A0 to 0x008CF8F0, and the last one is the constructor of CCreatureAction_TentacleStrikeGetHit. Behind them stand only functions made on demand: 0x008CF920, 0x008CF990 and 0x008CFA10, each with the small virtual functions of its class, then those of TentacleStrikeGetHit without a constructor. Ego_r.pdb agrees for CCreatureAction_TentacleStrikeLoop: the constructor of TentacleStrikeGetHit is number 11 there, directly behind the own functions, and the one of TentacleStrikeLoop number 14, between the small virtual functions of two classes. The order in FableWin.pdb proves nothing and is not used. 0x008CF8F0 is an ordinary function of the file and stays strong.

**CCreatureAction_SummonerSheatheWeapon.** 0x008CBF00 is its constructor (RTTI of the table 0x0128360C). Its base is CCreatureAction_SheatheWeapons, whose constructor (home 0x008CC370) is expanded there: the store of 0 at +0x114 in 0x008CBF00 is that constructor's PlayedSound(false). engine/CCreatureAction_SummonerSheatheWeapon.h shows that base.

**New headers** (one class each, used by more than one row):

- engine/CCreatureAction_SummonerSummonOutOf.h
- engine/CCreatureAction_TentacleIdle.h
- engine/CCreatureAction_TentacleStrikeLoop.h
- engine/CCreatureAction_TentacleStrikeOutOf.h

**Edited headers and new switches** (off by default, no change for a row that does not set them):

| Header | Switch | What it does | Rows that set it |
|---|---|---|---|
| engine/CCreatureAction_SheatheWeapons.h | FABLE_RETAIL_CCREATUREACTION_SHEATHEWEAPONS_INLINE_CTOR | the constructor with its body in the class | 0x008CBF00 |
| engine/CCreatureAction_SitDown.h | FABLE_RETAIL_CCREATUREACTION_SITDOWN_IMPLICIT_DTOR | no written destructor: the compiler writes it, as in Fable.exe | 0x008AB9D0 0x008AE2A0 |
| engine/CCreatureAction_SitDown.h | FABLE_RETAIL_VT_CCREATUREACTION_SITDOWN | the whole list of virtual functions, in the order of the FableWin.pdb class record; declarations only | 0x008AB9D0 0x008AE2A0 |
| engine/CCreatureAction_SummonerDead.h | FABLE_RETAIL_CCREATUREACTION_SUMMONERDEAD_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x008DFEF0 |
| engine/CCreatureAction_SummonerDead.h | FABLE_RETAIL_CCREATUREACTION_SUMMONERDEAD_INLINE_CTOR | the constructor with its body in the class | 0x008DFEF0 |
| engine/CCreatureAction_SummonerLightningOrbInto.h | FABLE_RETAIL_VT_CCREATUREACTION_SUMMONERLIGHTNINGORBINTO | the whole list of virtual functions, in the order of the FableWin.pdb class record; declarations only | 0x008CBD90 |
| engine/CCreatureAction_SummonerUnsheatheStrike.h | FABLE_RETAIL_CCREATUREACTION_SUMMONERUNSHEATHESTRIKE_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x008CBEE0 |
| engine/CCreatureAction_TentacleIdle.h | FABLE_RETAIL_CCREATUREACTION_TENTACLEIDLE_INLINE_CTOR | the constructor with its body in the class | 0x008CF610 0x009250F0 |
| engine/CCreatureAction_TentacleRise.h | FABLE_RETAIL_CCREATUREACTION_TENTACLERISE_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x008CF610 0x00925170 |
| engine/CCreatureAction_TentacleRise.h | FABLE_RETAIL_CCREATUREACTION_TENTACLERISE_INLINE_CTOR | the constructor with its body in the class | 0x008CF610 0x00925170 |
| engine/CCreatureAction_TentacleStrikeGetHit.h | FABLE_RETAIL_CCREATUREACTION_TENTACLESTRIKEGETHIT_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x008CF8F0 |
| engine/CCreatureAction_TentacleStrikeInto.h | FABLE_RETAIL_CCREATUREACTION_TENTACLESTRIKEINTO_CONSTRUCTORS | declares the constructors of the class (and Clone where the class had none) | 0x008CF700 0x009251E0 |
| engine/CCreatureAction_TentacleStrikeInto.h | FABLE_RETAIL_CCREATUREACTION_TENTACLESTRIKEINTO_INLINE_CTOR | the constructor with its body in the class | 0x008CF700 0x009251E0 |
| engine/CCreatureAction_TentacleStrikeLoop.h | FABLE_RETAIL_CCREATUREACTION_TENTACLESTRIKELOOP_INLINE_CTOR | the constructor with its body in the class | 0x008CF700 |
| engine/CCreatureAction_TentacleStrikeOutOf.h | FABLE_RETAIL_CCREATUREACTION_TENTACLESTRIKEOUTOF_INLINE_CTOR | the constructor with its body in the class | 0x008CF7D0 |

**0x008CF8F0 keeps its size mode.** At HEAD the whole file of this constructor is size-mode code, so its deleting destructor was not the one of Fable.exe (0x008CFB20, speed mode). Now only the constructor is in size mode, and an unused inline function in front of it (`Fidelity: scaffolding, not retail`) gives the deleting destructor speed mode. The copy equals its home.

**Right name against the old home name.** 0x008CBD90 calls the constructor of CCombatActionBase 0x00857F30 by its PDB name `??0CCombatActionBase@@QAE@AAVCThingCreatureBase@@AAVCThing@@JABVCSoundPair@@@Z`. The home still has an old name; C_SIG_4 gives it this one.

**Three landed rows run with the kit.** 0x008CFAC0, 0x008CFB00 and 0x008E4DE0 are thin rows of three files that the kit changes (0x008CF610, 0x008CF7D0, 0x008DFEF0). Their own texts stay as they are, and their functions keep Fable.exe's bytes. So the checks below count 29 rows, not 26.

**Tests.** No test changes. Every row's test was run with the new text and passes.

**Comments.** Comment lines in the rows of the kit that described the old local class, or said that the rest of the table is missing, are corrected.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse; better in 0x008AB9D0, 0x008AE2A0, 0x008CBD50, 0x008CBD90, 0x008CBEE0, 0x008CBF00, 0x008CC370, 0x008CF610, 0x008CF700, 0x008CF7D0, 0x008CF8F0, 0x008CF920, 0x008CF990, 0x008CFA10, 0x008DFEF0, 0x008E4B80, 0x009250F0, 0x00925170, 0x009251E0, 0x00925250, 0x009252C0.
- No used copy in the kit's objects differs from its home.

## 3. Open work

- Called by the right name here, while the row of the home still has another name: 0x00693B30, 0x00857F30.
- Rows outside the kit that still call one of these functions by another name (target: rows): 0x00693B30: 22 rows; 0x00693EF0: 0x0084AC70, 0x0093A5C0, 0x0093A8C0, 0x00948D40, 0x00948EF0; 0x00857F30: 56 rows; 0x008AB9D0: 0x0090F830.
- 0x0090F830 calls the constructor of CCreatureAction_SitDown under its old spelling; the row is in C_SIG_5.
- The other tables of the group ACTION are in C_ACTION_1 to C_ACTION_10, C_NYMPH_1, C_KRAKEN_1, C_SUMMONER_1 and in the kits of the other builders.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 29.
- Behaviour tests (`logs/kit_tests.log`): 29 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 29 rows pass, 0 stop.
- Call targets (step 4c): C_ACTION_11: 115 references, 0 BAD, 0 BAD VALUE, 3 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
- Row data (step 4d): C_ACTION_11: 29 rows read, 1 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 29 row objects, 0 clashes; 15 new self names, 6 identical pick-any copies elsewhere, 0 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 0; NONAME lines 0.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_ACTION_11 renamed homes 9 call sites 19 groups to look at 5 (read by hand: 0x0090F830 calls 0x008AB9D0 by its old spelling, see section 3; 0x0093B1D0 and 0x006F5C10 have no entry in the census, their texts declare 0x008AB9D0, 0x008ABAA0, 0x008CC370 and 0x008CF8F0 by the names of this kit).
- Local classes (`local_models.py`): 26 sources, 0 new models, OK.
- Access letters against the PDBs (`access.py`): 283 names, 0 wrong.
- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): passed on this build (`logs/precheck.log`, last line).
- **Selection change (step 7d).** 11 homes, 0x008ABAA0, 0x008CC370, 0x008CC4C0, 0x008CC4E0, 0x008CF920, 0x008CF990, 0x008CFA10, 0x008CFAE0, 0x008E4B80, 0x00925250, 0x009252C0, go from strong to pick-any: 3 deleting destructors, 8 with the reason in HOME_CHANGE.tsv (0x008ABAA0, 0x008CC370, 0x008CF920, 0x008CF990, 0x008CFA10, 0x008E4B80, 0x00925250, 0x009252C0).
- Full gate, all steps, on this stage: GATES_PASS on 9e061576df (`logs/land_check.log`).

## Landing

- Queue subject: land: 13 creature-action class tables have their whole list of functions
- Body: The constructors and copy functions of these creature actions wrote class tables that were too short or named functions without a home. The shared action headers now declare the whole list, and every row that holds one of the tables uses them. 6 functions of the tables get their real names. No function changes.
