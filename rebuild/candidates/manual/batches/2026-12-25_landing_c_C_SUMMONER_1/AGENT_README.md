# C_SUMMONER_1: the class tables of the three Summoner actions are whole, and the actions share one source file

Account C link-first kit, from A's list of wrong and short class tables (group ACTION). No function changes: every row's own bytes are Fable.exe's before and after.

## 1. What changes

19 rows. 13 functions take another name; the others keep theirs and only call by better names. Shared headers: 4 edited, 1 new; see below.

**Own names.** The names are shortened (no `class`, no allocator); the exact spellings are in logs/C_SUMMONER_1.tsv.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x00970240 | `CCreatureAction_SummonerLightningIdle::CCreatureAction_SummonerLightningIdle(CThingCrea...` | ``anonymous namespace'::CCreatureAction_SummonerLightningIdle::CCreatureAction_SummonerLightningIdle(CThingCreatureBase &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00970280 | `void `anonymous namespace'::CCreatureAction_SummonerLightningIdle::Initialise(void)` | `void `anonymous namespace'::CCreatureAction_SummonerLightningIdle::Initialise(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x009702D0 | `CCreatureAction_SummonerCharge::CCreatureAction_SummonerCharge(CThingCreatureBase *, CT...` | ``anonymous namespace'::CCreatureAction_SummonerCharge::CCreatureAction_SummonerCharge(CThingCreatureBase &, CThing &)` | FableWin.pdb, Ego_d.pdb |
| 0x00970320 | `void `anonymous namespace'::CCreatureAction_SummonerCharge::Initialise(void)` | `void `anonymous namespace'::CCreatureAction_SummonerCharge::Initialise(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00970370 | `CCreatureAction_SummonerChargeSuccess::CCreatureAction_SummonerChargeSuccess(CThingCrea...` | ``anonymous namespace'::CCreatureAction_SummonerChargeSuccess::CCreatureAction_SummonerChargeSuccess(CThingCreatureBase &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x009703D0 | `void CCreatureAction_SummonerChargeSuccess::Initialise(void)` | `void `anonymous namespace'::CCreatureAction_SummonerChargeSuccess::Initialise(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00970420 | ``anonymous namespace'::CCreatureAction_SummonerChargeSuccess::CCreatureAction_SummonerC...` | ``anonymous namespace'::CCreatureAction_SummonerChargeSuccess::CCreatureAction_SummonerChargeSuccess(CThingCreatureBase &, CThing &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00970470 | `void * CCreatureAction_SummonerLightningIdle_scalar_deleting_destructor(CCreatureAction...` | `void * `anonymous namespace'::CCreatureAction_SummonerLightningIdle::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00970490 | `void * CCreatureAction_SummonerCharge_scalar_deleting_destructor(CCreatureAction_Summon...` | `void * `anonymous namespace'::CCreatureAction_SummonerCharge::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x009704B0 | `void * CCreatureAction_SummonerChargeSuccess::ScalarDeletingDestructor(unsigned int)` | `void * `anonymous namespace'::CCreatureAction_SummonerChargeSuccess::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x009704D0 | `CCombatActionBase * CCreatureAction_SummonerLightningIdle::Clone(void)` | `CCreatureActionBase * `anonymous namespace'::CCreatureAction_SummonerLightningIdle::Clone(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00970500 | `CCombatActionBase * CCreatureAction_SummonerCharge::Clone(void)` | `CCreatureActionBase * `anonymous namespace'::CCreatureAction_SummonerCharge::Clone(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00970530 | `CCombatActionBase * CCreatureAction_SummonerChargeSuccess::Clone(void)` | `CCreatureActionBase * `anonymous namespace'::CCreatureAction_SummonerChargeSuccess::Clone(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |

**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe (calls to the rows above not repeated):

| Target | Name | Rows |
|---|---|---|
| 0x00692620 | `long CCreatureActionBase::GetActionID(void) const` | 0x0096FF10 |
| 0x00747B80 | `void CTCStealth::SetAsInDanger(CThing const &, NStealth::EDangerStatus)` | 0x0096FF10 |
| 0x00857F30 | `CCombatActionBase::CCombatActionBase(CThingCreatureBase &, CThing &, long, CSoundPair const &)` | 0x0096FF10, 0x009702D0 |
| 0x00970240 | ``anonymous namespace'::CCreatureAction_SummonerLightningIdle::CCreatureAction_SummonerLightningIdle(CThingCreatureBas...` | 0x0096FCD0 |
| 0x00970370 | ``anonymous namespace'::CCreatureAction_SummonerChargeSuccess::CCreatureAction_SummonerChargeSuccess(CThingCreatureBas...` | 0x0096FF10 |
| 0x00970420 | ``anonymous namespace'::CCreatureAction_SummonerChargeSuccess::CCreatureAction_SummonerChargeSuccess(CThingCreatureBas...` | 0x0096FF10 |
| 0x0097DA40 | `EAIActionReturn CAIStateGroupBase::AIAction_CombatPerformActionAndWait(CCombatActionBase const &, bool)` | 0x0096FCD0, 0x0096FF10 |
| 0x0129708C | `const `anonymous namespace'::CCreatureAction_SummonerLightningIdle::`vftable'` | 0x00970240, 0x009704D0 |
| 0x012971EC | `const `anonymous namespace'::CCreatureAction_SummonerCharge::`vftable'` | 0x0096FF10, 0x009702D0, 0x00970500 |
| 0x0129733C | `const `anonymous namespace'::CCreatureAction_SummonerChargeSuccess::`vftable'` | 0x00970370, 0x00970530 |

**Not a plain rename.** The rows wrote the class tables of three actions of the Summoner too short: each row had its own small copy of the class, with one or two virtual functions. Fable.exe has 81 slots in each table, and a call through a missing slot would read the bytes behind the table.

**Tables, slots before and after.** The length was read in Fable.exe, up to the next word that is no code address. "Wrong slots" are the ones whose function has no home under the name in the table, or another home than Fable.exe's.

| Table | Class | Slots in Fable.exe | Slots at HEAD | Wrong slots at HEAD | Slots now | Rows that wrote it at HEAD |
|---|---|---|---|---|---|---|
| 0x0129708C | CCreatureAction_SummonerLightningIdle | 81 | 1 | 1 | 81 | 0x00970240 0x009704D0 |
| 0x012971EC | CCreatureAction_SummonerCharge | 81 | 1, 2 | 1, 2 | 81 | 0x0096FF10 0x009702D0 0x00970500 |
| 0x0129733C | CCreatureAction_SummonerChargeSuccess | 81 | 1 | 0, 1 | 81 | 0x00970370 0x00970420 0x00970530 |

**The classes are private to one source file.** Ego_r.pdb, FableWin.pdb and Ego_d.pdb have the three action classes in an unnamed namespace, and their functions in one object file, ai_state_group_summoner_lightning_attack.obj. So the unit is that file: the row 0x00970240 now holds the 14 written functions of the namespace that are landed, in the order of Fable.exe, and the class definitions come from the two state-group headers. The other 16 rows of the actions include it and add no code. The deleting destructors 0x00970470, 0x00970490 and 0x009704B0 are written by the compiler beside the class tables.

**How the two callers reach these functions.** 0x0096FCD0 (CAIStateGroup_SummonerLightningAttack::Update) and 0x0096FF10 (CAIStateGroup_SummonerCharge::Update) construct the actions. A name of an unnamed namespace holds a hash of the file it is compiled in, so a caller in another file could not be linked to these constructors. Both callers include the file of 0x00970240, as in the game, where all of this is one object. No call depends on the table line alone.

**NOHOME_BOOK.tsv.** Every row of the unit makes the three deleting destructors of the namespace again, each under the hash of its own object, so step 5 finds no home for the copy that a row reaches. The three lines give the address of each home, as for CShaderStats in B_SHADERSTATS_1. The gate then compares each copy with Fable.exe at that address, and the row at the address has the same name.

**The hash in the names.** Names of this namespace take `?A0xe09fd86b`, the one in Fable.exe's own RTTI names of the three classes; the PDBs have `?A0x0ef6cb01`, of their own builds. The rule is A's, log entry of 2026-12-25 13:55 UTC, now in EXTRA_RULES.md. 3 rows had a hash that neither Fable.exe nor a PDB has. Only the hash changes there:

| Row | Hash before | Name now |
|---|---|---|
| 0x00970280 | ?A0xce742039 | `?Initialise@CCreatureAction_SummonerLightningIdle@?A0xe09fd86b@@UAEXXZ` |
| 0x00970320 | ?A0xd5bb0e86 | `?Initialise@CCreatureAction_SummonerCharge@?A0xe09fd86b@@UAEXXZ` |
| 0x00970420 | ?A0xffec7bd4 | `??0CCreatureAction_SummonerChargeSuccess@?A0xe09fd86b@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z` |

0x00970310, 0x009703B0, 0x009703C0 and 0x00970410 have the right name at HEAD and keep it; only the hash in their `// Leaf:` lines changes, which came from the folder the row was built in. LEAFEQ.tsv holds the names without the digits.

**Renamed homes.** 10 functions take the name that the PDBs have; the class, the parameter types or the kind of function were wrong or made up:

| Row | Name before | Name now |
|---|---|---|
| 0x00970240 | `??0CCreatureAction_SummonerLightningIdle@@QAE@PAVCThingCreatureBase@@@Z` | `??0CCreatureAction_SummonerLightningIdle@?A0xe09fd86b@@QAE@AAVCThingCreatureBase@@@Z` |
| 0x009702D0 | `??0CCreatureAction_SummonerCharge@@QAE@PAVCThingCreatureBase@@PAVCThing@@@Z` | `??0CCreatureAction_SummonerCharge@?A0xe09fd86b@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z` |
| 0x00970370 | `??0CCreatureAction_SummonerChargeSuccess@@QAE@PAVCThingCreatureBase@@@Z` | `??0CCreatureAction_SummonerChargeSuccess@?A0xe09fd86b@@QAE@AAVCThingCreatureBase@@@Z` |
| 0x009703D0 | `?Initialise@CCreatureAction_SummonerChargeSuccess@@UAEXXZ` | `?Initialise@CCreatureAction_SummonerChargeSuccess@?A0xe09fd86b@@UAEXXZ` |
| 0x00970470 | `?CCreatureAction_SummonerLightningIdle_scalar_deleting_destructor@@YIPAXPAUCCreatureAction_SummonerLightningIdle@@HI@Z` | `??_GCCreatureAction_SummonerLightningIdle@?A0xe09fd86b@@UAEPAXI@Z` |
| 0x00970490 | `?CCreatureAction_SummonerCharge_scalar_deleting_destructor@@YIPAXPAUCCreatureAction_SummonerCharge@@HI@Z` | `??_GCCreatureAction_SummonerCharge@?A0xe09fd86b@@UAEPAXI@Z` |
| 0x009704B0 | `?ScalarDeletingDestructor@CCreatureAction_SummonerChargeSuccess@@QAEPAXI@Z` | `??_GCCreatureAction_SummonerChargeSuccess@?A0xe09fd86b@@UAEPAXI@Z` |
| 0x009704D0 | `?Clone@CCreatureAction_SummonerLightningIdle@@QAEPAVCCombatActionBase@@XZ` | `?Clone@CCreatureAction_SummonerLightningIdle@?A0xe09fd86b@@UBEPAVCCreatureActionBase@@XZ` |
| 0x00970500 | `?Clone@CCreatureAction_SummonerCharge@@QAEPAVCCombatActionBase@@XZ` | `?Clone@CCreatureAction_SummonerCharge@?A0xe09fd86b@@EBEPAVCCreatureActionBase@@XZ` |
| 0x00970530 | `?Clone@CCreatureAction_SummonerChargeSuccess@@QAEPAVCCombatActionBase@@XZ` | `?Clone@CCreatureAction_SummonerChargeSuccess@?A0xe09fd86b@@EBEPAVCCreatureActionBase@@XZ` |

**Two callers named other classes.** 0x0096FCD0 called the constructor 0x00970240 as CCreatureAction_SummonerLightningOrbOutOfGroundSmash. 0x0096FF10 called 0x00970370 and 0x00970420 as CCreatureAction_SummonerChargeOutOf, and wrote the table 0x012971EC as that of CCreatureAction_SummonerChargeInto. The RTTI names of the tables that these constructors store say which classes they are.

**Local classes replaced by shared headers.** No row has a class of its own any more:

| Row | Local classes at HEAD that are gone |
|---|---|
| 0x0096FCD0 | CAIBrain CAIStateGroupBase CAIStateGroup_SummonerLightningAttack CCombatActionBase CCreatureActionBase CCreatureAction_SummonerLightningOrbInto CCreatureAction_SummonerLightningOrbOutOfGroundSmash CCreatureAction_SummonerSheatheWeapon CMainGameComponent CSummonerDef CTCCarrying CTCStealth CThingCreatureBase CWorld |
| 0x0096FF10 | C2DVector CAIBrain CAIStateGroupBase CAIStateGroup_SummonerCharge CCombatActionBase CCreatureActionBase CCreatureAction_SummonerChargeInto CCreatureAction_SummonerChargeOutOf CCurrentAction CMainGameComponent CSoundPair CSummonerDef CTCStealth CThingCreatureBase CWorld |
| 0x00970240 | CCombatActionBase CCreatureAction_SummonerLightningIdle CSoundPair |
| 0x00970280 | CCombatActionBase CCreatureAction_SummonerLightningIdle |
| 0x009702D0 | CCombatActionBase CCreatureAction_SummonerCharge CSoundPair |
| 0x00970320 | CCombatActionBase CCreatureAction_SummonerCharge |
| 0x00970370 | CCombatActionBase CCreatureAction_SummonerChargeSuccess CSoundPair |
| 0x009703D0 | CCombatActionBase CCreatureAction_SummonerChargeSuccess |
| 0x00970420 | CCombatActionBase CCreatureAction_SummonerChargeSuccess CSoundPair CThingCreatureBase |
| 0x00970470 | CCombatActionBase CCreatureAction_SummonerLightningIdle |
| 0x00970490 | CCombatActionBase CCreatureAction_SummonerCharge |
| 0x009704B0 | CCreatureAction_SummonerChargeSuccess |
| 0x009704D0 | CCombatActionBase CCreatureAction_SummonerLightningIdle |
| 0x00970500 | CCombatActionBase CCreatureAction_SummonerCharge |
| 0x00970530 | CCombatActionBase CCreatureAction_SummonerChargeSuccess |

**Edited headers.** Every edit stands behind a new switch that is off by default, so no other row changes. New header: engine/CCreatureAction_SummonerSheatheWeapon.h, the action that 0x0096FCD0 starts.

| Header | Switch | What it does | Row |
|---|---|---|---|
| engine/CAIStateGroup_SummonerCharge.h | FABLE_RETAIL_CAISTATEGROUP_SUMMONERCHARGE_TYPED_MEMBERS | PTarget and PDef with their types of Ego_r.pdb | 0x00970240 |
| engine/CAIStateGroup_SummonerLightningAttack.h | FABLE_RETAIL_CAISTATEGROUP_SUMMONERLIGHTNINGATTACK_TYPED_MEMBERS | the same two members | 0x00970240 |
| engine/CAIStateGroup_SummonerLightningAttack.h | FABLE_RETAIL_SUMMONERLIGHTNING_ACTIONS | the class CCreatureAction_SummonerLightningIdle | 0x00970240 |
| engine/CCreatureAction_SummonerLightningOrbInto.h | FABLE_RETAIL_CCREATUREACTION_SUMMONERLIGHTNINGORBINTO_DTOR_CALLED | declares the destructor, whose own copy 0x00719C30 the row calls | 0x0096FCD0 |
| engine/CThingAICreature.h | FABLE_RETAIL_CTHINGAICREATURE_ISAISUSPENDED | IsAISuspended, inline as in Fable.exe | 0x0096FCD0 |

**Right name against the old home name.** The rows call the constructor of CCombatActionBase 0x00857F30 by its PDB name `??0CCombatActionBase@@QAE@AAVCThingCreatureBase@@AAVCThing@@JABVCSoundPair@@@Z`. The home still has an old name; C_SIG_4 gives it this one.

**Lines in EXPECTED_MOVES.tsv written by hand.** The build does not foresee that the tracker counts a name with the hash of Fable.exe's RTTI as the PDB's. Measured, the 11 functions and the three tables all end as proven by the PDBs, and the lines say so.

**An outside copy goes.** At HEAD 0x0096FF10 wrote a deleting destructor of the made-up class CCreatureAction_SummonerChargeInto that differs from Fable.exe and stood in its class table. It is gone with that class.

**Tests.** No test changes. Every row's test was run with the new text and passes.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse; better in 0x0096FF10, 0x00970240, 0x009702D0, 0x00970370, 0x00970420, 0x009704D0, 0x00970500, 0x00970530.
- No used copy in the kit's objects differs from its home.

## 3. Open work

- Called by the right name here, while the row of the home still has another name: 0x00857F30.
- Rows outside the kit that still call one of these functions by another name (target: rows): 0x00747B80: 0x006EDA80; 0x00857F30: 12 rows; 0x0097DA40: 0x009624D0.
- CCreatureAction_SummonerChargeFailure, a further action class with a layout in Ego_r.pdb, is not in the kit: no function of it was found in this range of Fable.exe.
- The other tables of the group ACTION are in the C_ACTION kits, C_NYMPH_1, C_KRAKEN_1 and in the kits of the other builders.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 19.
- Behaviour tests (`logs/kit_tests.log`): 19 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 19 rows pass, 0 stop.
- Call targets (step 4c): C_SUMMONER_1: 102 references, 0 BAD, 0 BAD VALUE, 3 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
- Row data (step 4d): C_SUMMONER_1: 19 rows read, 3 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 19 row objects, 0 clashes; 12 new self names, 0 identical pick-any copies elsewhere, 0 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 0; NONAME lines 0.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_SUMMONER_1 renamed homes 15 call sites 3 groups to look at 0
- Local classes (`local_models.py`): 19 sources, 0 new models, OK.
- Access letters against the PDBs (`access.py`): 245 names, 0 wrong.
- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): passed on this build (`logs/precheck.log`, last line).
- Full gate, all steps, from two root paths, because the names hold `?A0x`: GATES_PASS on 7600d1cdbf in the tree `wt_cb2` (`logs/land_check_path1.log`) and on c69789cd52 in the tree `wt_cb2_g` (`logs/land_check.log`).

## Landing

- Queue subject: land: the three Summoner actions have whole class tables and one source file
- Body: Nineteen rows wrote or used the tables of the Summoner's lightning and charge actions with one or two slots instead of 81, each with its own copy of the class. The classes are private to one source file in the game, so one row now holds that file's functions and the others include it. 10 functions get their PDB names, 3 more the hash of Fable.exe. No function changes.
