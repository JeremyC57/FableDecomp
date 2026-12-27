# C_ACTION_2: 3 class tables of the creature actions get their whole list of functions, sixth part

Account C link-first kit, from A's list of wrong and short class tables (group ACTION). No function changes: every row's own bytes are Fable.exe's before and after.

## 1. What changes

10 rows. 6 functions take another name; the others keep theirs and only call by better names. Shared headers: 2 edited, 1 new; see below.

**Own names.** The names are shortened (no `class`, no allocator); the exact spellings are in logs/C_ACTION_2.tsv.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x008C94D0 | `CCreatureAction_BanditKingStuck::CCreatureAction_BanditKingStuck(CThingCreatureBase *, ...` | `CCreatureAction_BanditKingStuck::CCreatureAction_BanditKingStuck(CThingCreatureBase &, CThing &, long, CThing *, CThing *)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008C95B0 | `CCreatureAction_BanditKingUnstuck::CCreatureAction_BanditKingUnstuck(CThingCreatureBase...` | `CCreatureAction_BanditKingUnstuck::CCreatureAction_BanditKingUnstuck(CThingCreatureBase &, CThing &)` | FableWin.pdb, Ego_d.pdb |
| 0x008C9610 | `unsigned char CCreatureAction_BanditKingUnstuck_Methods::IsKnockdownStrike(void)` | `bool CCreatureAction_BanditKingUnstuck::IsKnockdownStrike(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008C9620 | `CCreatureAction_BanditKingUnstuck::CCreatureAction_BanditKingUnstuck(CThingCreatureBase *)` | `CCreatureAction_BanditKingUnstuck::CCreatureAction_BanditKingUnstuck(CThingCreatureBase &)` | FableWin.pdb, Ego_d.pdb |
| 0x008C96D0 | `void * CCreatureAction_BanditKingUnstuck_scalar_deleting_destructor(CCreatureAction_Ban...` | `void * CCreatureAction_BanditKingUnstuck::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008C98E0 | `CBase_0062f3b0 * CCreatureAction_BanditKingUnstuck::Clone(void)` | `CCreatureActionBase * CCreatureAction_BanditKingUnstuck::Clone(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |

**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe (calls to the rows above not repeated):

| Target | Name | Rows |
|---|---|---|
| 0x0062F3B0 | `CCombatActionBase::CCombatActionBase(CCombatActionBase const &)` | 0x008C98E0 |
| 0x00857F30 | `CCombatActionBase::CCombatActionBase(CThingCreatureBase &, CThing &, long, CSoundPair const &)` | 0x008C94D0, 0x008C95B0 |
| 0x01238C6C | `const CIntelligentPointer<CThing>::`vftable'` | 0x008C8F70, 0x008C91E0, 0x008C94D0 |

**Not a plain rename.** The rows below wrote class tables that were too short or named functions that no landed row has: the local class, or the shared header, left out functions that Fable.exe has in the table. A call through a missing slot would read the bytes behind the table. The kit has 10 rows: the constructors, copy functions (`Clone`) and other rows that hold one of the 3 tables, and the homes of functions that stand in them under a wrong name.

**Tables, slots before and after.** The length was read in Fable.exe, up to the next word that is no code address. An action of CCreatureActionBase has 70 slots, one of CCombatActionBase 81 or more. "Wrong slots" are the ones whose function has no home under the name in the table, or another home than Fable.exe's.

| Table | Class | Slots in Fable.exe | Slots at HEAD | Wrong slots at HEAD | Slots now | Rows |
|---|---|---|---|---|---|---|
| 0x01281C54 | CCreatureAction_BanditKingStuck | 81 | 1 | 1 | 81 | 0x008C94D0 |
| 0x01281D9C | CCreatureAction_BanditKingUnstuck | 81 | 1, 2, 3 | 1, 3 | 81 | 0x008C8C30 0x008C8F70 0x008C91E0 0x008C95B0 0x008C9620 0x008C96D0 0x008C98E0 |
| 0x01281EE4 | CCreatureAction_BanditKingStuckGetHit | 81 | 1 | 1 | 81 | 0x008C91B0 |

**Renamed homes.** 6 functions stand in these tables, or are called from the rows, under a wrong or made-up name. All new names are in the PDBs.

| Row | Name before | Name now |
|---|---|---|
| 0x008C94D0 | `??0CCreatureAction_BanditKingStuck@@QAE@PAVCThingCreatureBase@@PAVCThing@@J11@Z` | `??0CCreatureAction_BanditKingStuck@@QAE@AAVCThingCreatureBase@@AAVCThing@@JPAV2@2@Z` |
| 0x008C95B0 | `??0CCreatureAction_BanditKingUnstuck@@QAE@PAVCThingCreatureBase@@PAVCThing@@@Z` | `??0CCreatureAction_BanditKingUnstuck@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z` |
| 0x008C9610 | `?IsKnockdownStrike@CCreatureAction_BanditKingUnstuck_Methods@@QAEEXZ` | `?IsKnockdownStrike@CCreatureAction_BanditKingUnstuck@@UBE_NXZ` |
| 0x008C9620 | `??0CCreatureAction_BanditKingUnstuck@@QAE@PAVCThingCreatureBase@@@Z` | `??0CCreatureAction_BanditKingUnstuck@@QAE@AAVCThingCreatureBase@@@Z` |
| 0x008C96D0 | `?CCreatureAction_BanditKingUnstuck_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_BanditKingUnstuck@@HI@Z` | `??_GCCreatureAction_BanditKingUnstuck@@UAEPAXI@Z` |
| 0x008C98E0 | `?Clone@CCreatureAction_BanditKingUnstuck@@QAEPAUCBase_0062f3b0@@XZ` | `?Clone@CCreatureAction_BanditKingUnstuck@@UBEPAVCCreatureActionBase@@XZ` |

**Deleting destructors.** 1 home of slot 0 had a made-up name and a hand-written body. The compiler writes this function beside the class table, and the file of another row of the class, mostly the constructor's, emits it now byte for byte as in Fable.exe. So each of these rows is a thin row of that file, without code of its own: 0x008C96D0. The gate does not ask a HOME_CHANGE line for a deleting destructor.

**Local classes replaced by shared headers.** These rows wrote their own copies of classes that have a shared header, or that more than one row needs. A small unused function in some files makes the compiler write a copy of a constructor that is inline in the class.

| Row | Local classes at HEAD that are gone | Local classes that stay |
|---|---|---|
| 0x008C8C30 | CBossDef CCombatActionBase CCreatureActionBase CCreatureAction_BanditKingLunge CCreatureAction_BanditKingStuck CCreatureAction_BanditKingUnstuck CCreaturePointer CSoundPair CTCBoss CTCCreatureModeManager CTCDPhysicalObstruction CTCHitLocations CTCPhysicsBase CThingCreatureBase | none |
| 0x008C8F70 | CBaseIntelligentPointer CCombatActionBase CCreatureAction_BanditKingStuck CCreatureAction_BanditKingUnstuck CCreaturePointer CIntelligentPointer CSoundPair CThingCreatureBase | none |
| 0x008C91B0 | CCombatActionBase CCreatureAction_BanditKingStuckGetHit | none |
| 0x008C91E0 | CBaseIntelligentPointer CCombatActionBase CCreatureAction_BanditKingStuckGetHit CCreatureAction_BanditKingUnstuck CCreaturePointer CIntelligentPointer CSoundPair CThingCreatureBase | none |
| 0x008C94D0 | CBaseIntelligentPointer CCombatActionBase CCreatureAction_BanditKingStuck CIntelligentPointer CSoundPair | none |
| 0x008C95B0 | CCombatActionBase CCreatureAction_BanditKingUnstuck CSoundPair | none |
| 0x008C9610 | CCreatureAction_BanditKingUnstuck_Methods | none |
| 0x008C9620 | CCombatActionBase CCreatureAction_BanditKingUnstuck CSoundPair | none |
| 0x008C96D0 | CCombatActionBase CCreatureAction_BanditKingUnstuck | none |
| 0x008C98E0 | CBase_0062f3b0 CCreatureAction_BanditKingUnstuck | none |

**New headers** (one class each, used by more than one row):

- engine/CCreatureAction_BanditKingStuckGetHit.h

**Edited headers and new switches** (off by default, no change for a row that does not set them):

| Header | Switch | What it does | Rows that set it |
|---|---|---|---|
| engine/CCreatureAction_BanditKingStuck.h | FABLE_RETAIL_CCREATUREACTION_BANDITKINGSTUCK_POINTER_MEMBERS | the two pointers PObstruction and PStuckEffect with the type of both PDBs, CIntelligentPointer<CThing>, in place of byte arrays | 0x008C8C30 0x008C8F70 0x008C94D0 |
| engine/CCreatureAction_BanditKingStuck.h | FABLE_RETAIL_VT_CCREATUREACTION_BANDITKINGSTUCK | the whole list of virtual functions, in the order of the FableWin.pdb class record; declarations only | none by itself: the switch of a derived class sets it |
| engine/CCreatureAction_BanditKingUnstuck.h | FABLE_RETAIL_CCREATUREACTION_BANDITKINGUNSTUCK_CREATURE_CTOR_INLINE | the constructor with the creature only has its body in the class | 0x008C8C30 0x008C8F70 0x008C91E0 0x008C95B0 0x008C9620 |
| engine/CCreatureAction_BanditKingUnstuck.h | FABLE_RETAIL_CCREATUREACTION_BANDITKINGUNSTUCK_NATURAL | natural alignment, without named tail bytes; same size and offsets | 0x008C8C30 0x008C8F70 0x008C91E0 0x008C95B0 0x008C9610 0x008C9620 0x008C98E0 |
| engine/CCreatureAction_BanditKingUnstuck.h | FABLE_RETAIL_VT_CCREATUREACTION_BANDITKINGUNSTUCK | the whole list of virtual functions, in the order of the FableWin.pdb class record; declarations only | 0x008C8C30 0x008C8F70 0x008C91E0 0x008C95B0 0x008C9610 0x008C9620 0x008C98E0 |

**One constructor changes from strong to pick-any (HOME_CHANGE.tsv), with the agreement of account A (their MAY list, 5eac8834f7).** 0x008C9620, the constructor of CCreatureAction_BanditKingUnstuck with the creature only, was written in the class. The main reason is its place: in Fable.exe it stands at the end of the run of functions made on demand 0x008C9560 to 0x008C9620, in front of the deleting destructors that begin at 0x008C9670. In FableWin.pdb (combat_action_bandit_king.obj) it stands at 02a077c0, behind the functions of CCreatureAction_BanditKingStuck that were made on demand and in front of those of its own class, between FinishAction of CCreatureAction_BanditKingLunge (02a06790) and Initialise of CCreatureAction_BanditKingStuck (02a079a0): the place of a function made on demand for its first user. 0x008C8C30, 0x008C8F70 and 0x008C91E0 have the body expanded in place; the three probably come from the same source file, so that alone proves nothing.

**Right name against the old home name.** The rows with a target call the constructor of CCombatActionBase 0x00857F30 by its PDB name `??0CCombatActionBase@@QAE@AAVCThingCreatureBase@@AAVCThing@@JABVCSoundPair@@@Z`. Its home still has an old name; C_SIG_4 gives it this one.

**Tests.** No test changes. Every row's test was run with the new text and passes.

**Comments.** Comment lines in the rows of the kit that described the old local class, or said that the rest of the table is missing, are corrected. The title lines of three constructors (0x008C94D0, 0x008C95B0, 0x008C9620) give the parameter types of their names now.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse; better in 0x008C8C30, 0x008C8F70, 0x008C91B0, 0x008C91E0, 0x008C94D0, 0x008C95B0, 0x008C9620, 0x008C98E0.
- No used copy in the kit's objects differs from its home.

## 3. Open work

- Called by the right name here, while the row of the home still has another name: 0x00857F30.
- Rows outside the kit that still call one of these functions by another name (target: rows): 0x0062F3B0: 0x006F89F0, 0x008B9240, 0x008BE820, 0x008C3D10, 0x008CEE70; 0x00857F30: 41 rows; 0x01238C6C: 90 rows.
- 0x012781FC (CCreatureAction_SitDown, rows 0x008AB9D0 and 0x008AE2A0) is in C_ACTION_11.
- The other tables of the group ACTION are in C_ACTION_1 to C_ACTION_10, C_NYMPH_1, C_KRAKEN_1, C_SUMMONER_1 and in the kits of the other builders.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 10.
- Behaviour tests (`logs/kit_tests.log`): 10 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 10 rows pass, 0 stop.
- Call targets (step 4c): C_ACTION_2: 125 references, 0 BAD, 0 BAD VALUE, 3 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
- Row data (step 4d): C_ACTION_2: 10 rows read, 5 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 10 row objects, 0 clashes; 7 new self names, 8 identical pick-any copies elsewhere, 0 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 0; NONAME lines 0.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_ACTION_2 renamed homes 7 call sites 3 groups to look at 0
- Local classes (`local_models.py`): 10 sources, 0 new models, OK.
- Access letters against the PDBs (`access.py`): 172 names, 0 wrong.
- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): passed on this build (`logs/precheck.log`, last line).
- **Selection change (step 7d).** 2 homes, 0x008C9620, 0x008C96D0, go from strong to pick-any: 1 deleting destructor, 1 with the reason in HOME_CHANGE.tsv (0x008C9620).
- Full gate, all steps, on this stage: GATES_PASS on 3f520c55d3 (`logs/land_check.log`).

## Landing

- Queue subject: land: 3 creature-action class tables have their whole list of functions
- Body: The constructors and copy functions of these creature actions wrote class tables that were too short or named functions without a home. The shared action headers now declare the whole list, and every row that holds one of the tables uses them. 6 functions of the tables get their real names. No function changes.
