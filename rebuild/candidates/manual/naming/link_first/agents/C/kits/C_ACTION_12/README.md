# C_ACTION_12: the recover actions and the explosion response write whole class tables, 24 rows

Account C link-first kit, from A's list of wrong and short class tables. No function changes: every row's own bytes are Fable.exe's before and after.

## 1. What changes

24 rows. 7 functions take another name; the others keep theirs and only call by better names. Shared headers: 5 edited, 2 new; see below.

**Own names.** The names are shortened (no `class`, no allocator); the exact spellings are in logs/C_ACTION_12.tsv.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x0066A670 | `void DestVal_Music_C(Owner *)` | `CCombatAction_GenericResponseToExplosion::~CCombatAction_GenericResponseToExplosion(void)` | FableWin.pdb, Ego_d.pdb |
| 0x0066A730 | `void * CCombatAction_GenericResponseToExplosion_CompositeScalarDeletingDestructor(void ...` | `void * CCombatAction_GenericResponseToExplosion::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x007F05F0 | `void * CCombatAction_GenericStrikeResponseKnockdownRecover::ScalarDeletingDestructor(un...` | `void * CCombatAction_GenericStrikeResponseKnockdownRecover::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x007F0630 | `bool CCombatAction_GenericStrikeResponseKnockdownRecoverFromDeath_IsPreventingQuickAcce...` | `bool CCombatAction_GenericStrikeResponseKnockdownRecoverFromDeath::IsPreventingQuickAccessItemUsage(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x007F06B0 | `void * CCombatAction_GenericStrikeResponseKnockdownRecoverBase_scalar_deleting_destruct...` | `void * CCombatAction_GenericStrikeResponseKnockdownRecoverBase::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x007F06D0 | `CCombatActionBase * CCombatAction_GenericStrikeResponseKnockdownRecoverFromDeath::Clone...` | `CCreatureActionBase * CCombatAction_GenericStrikeResponseKnockdownRecoverFromDeath::Clone(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008AE280 | `void * CCombatAction_RecoverFromStunned_scalar_deleting_destructor(CCombatAction_Recove...` | `void * CCombatAction_RecoverFromStunned::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |

**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe (calls to the rows above not repeated):

none

**Not a plain rename.** The rows had local copies of five action classes with one or two virtual functions, so their objects wrote class tables that were too short: 0x0127191C, 0x01271BAC, 0x01271A64, 0x0127851C and 0x0125AEDC. Seven functions had names that are in no PDB. A call through a missing slot would read the bytes behind the table. The kit has 24 rows.

**Class tables, slots before and after.** The length was read in Fable.exe. "Wrong slots" are the ones whose function has no home under the name in the table, or another home than Fable.exe's.

| Table | Class | Slots in Fable.exe | Slots at HEAD | Wrong slots at HEAD | Slots now | Wrong slots now | Rows |
|---|---|---|---|---|---|---|---|
| 0x01238C6C | `CIntelligentPointer<CThing>` | 1 | 1 | 0 | 1 | 0 | 0x00667450 0x0066A5B0 0x0066A650 0x0066A660 0x0066A670 0x0066A730 0x0066A7B0 0x0066A7E0 |
| 0x0125AEDC | `CCombatAction_GenericResponseToExplosion` | 81 | 1 | 1 | 81 | 0 | 0x00667450 0x0066A5B0 0x0066A650 0x0066A660 0x0066A670 0x0066A730 0x0066A7B0 0x0066A7E0 |
| 0x0127191C | `CCombatAction_GenericStrikeResponseKnockdownRecover` | 81 | 1, 12, 71 | 0, 11, 35 | 81 | 0 | 10 rows |
| 0x01271A64 | `CCombatAction_GenericStrikeResponseKnockdownRecoverFromDeath` | 81 | 1, 2 | 1, 2 | 81 | 0 | 9 rows |
| 0x01271BAC | `CCombatAction_GenericStrikeResponseKnockdownRecoverBase` | 81 | 1, 12 | 1, 12 | 81 | 0 | 16 rows |
| 0x0127851C | `CCombatAction_RecoverFromStunned` | 81 | 1, 2, 12 | 0, 2, 11 | 81 | 0 | 0x008A9610 0x008AE1B0 0x008AE280 0x008AE330 0x008DE650 |

**Renamed homes.** 7 homes change their name. All new names are in the PDBs.

| Row | Name before | Name now |
|---|---|---|
| 0x0066A670 | `?DestVal_Music_C@@YIXPAUOwner@@@Z` | `??1CCombatAction_GenericResponseToExplosion@@UAE@XZ` |
| 0x0066A730 | `?CCombatAction_GenericResponseToExplosion_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCCombatAction_GenericResponseToExplosion@@UAEPAXI@Z` |
| 0x007F05F0 | `?ScalarDeletingDestructor@CCombatAction_GenericStrikeResponseKnockdownRecover@@QAEPAXI@Z` | `??_GCCombatAction_GenericStrikeResponseKnockdownRecover@@UAEPAXI@Z` |
| 0x007F0630 | `?CCombatAction_GenericStrikeResponseKnockdownRecoverFromDeath_IsPreventingQuickAccessItemUsage@@YI_NXZ` | `?IsPreventingQuickAccessItemUsage@CCombatAction_GenericStrikeResponseKnockdownRecoverFromDeath@@UBE_NXZ` |
| 0x007F06B0 | `?CCombatAction_GenericStrikeResponseKnockdownRecoverBase_scalar_deleting_destructor@@YIPAXPAVCCombatAction_GenericStrikeResponseKnockdownRecoverBase@@HI@Z` | `??_GCCombatAction_GenericStrikeResponseKnockdownRecoverBase@@UAEPAXI@Z` |
| 0x007F06D0 | `?Clone@CCombatAction_GenericStrikeResponseKnockdownRecoverFromDeath@@QBEPAVCCombatActionBase@@XZ` | `?Clone@CCombatAction_GenericStrikeResponseKnockdownRecoverFromDeath@@UBEPAVCCreatureActionBase@@XZ` |
| 0x008AE280 | `?CCombatAction_RecoverFromStunned_scalar_deleting_destructor@@YIPAXPAVCCombatAction_RecoverFromStunned@@HI@Z` | `??_GCCombatAction_RecoverFromStunned@@UAEPAXI@Z` |

**Deleting destructors.** 4 homes of slot 0 had a made-up name and a hand-written body. The compiler writes this function beside the class table, and the file of another row of the class, mostly the constructor's, emits it now byte for byte as in Fable.exe. So each of these rows is a thin row of that file, without code of its own: 0x0066A730 0x007F05F0 0x007F06B0 0x008AE280. The gate does not ask a HOME_CHANGE line for a deleting destructor.

**Local classes replaced by shared headers.** These rows wrote their own copies of classes that have a shared header, or that more than one row needs.

| Row | Local classes at HEAD that are gone | Local classes that stay |
|---|---|---|
| 0x0066A5B0 | CBaseIntelligentPointer CCombatActionBase CCombatAction_GenericResponseToExplosion CIntelligentPointer CSoundPair | none |
| 0x0066A670 | CCombatActionBase Sub | none |
| 0x0066A730 | CCombatActionBase | none |
| 0x0066A7B0 | CCombatAction_GenericResponseToExplosion | none |
| 0x0066A7E0 | CBaseIntelligentPointer CCombatActionBase CCombatAction_GenericResponseToExplosion CIntelligentPointer | none |
| 0x007F04C0 | CCharString CCombatActionBase CCombatAction_GenericStrikeResponseKnockdownRecoverBase CCombatAction_GenericStrikeResponseKnockdownRecoverFromDeath CResurrectionItemDef CTCDParticleEmitter CThing CThingCreatureBase | CTCResurrectionItem |
| 0x007F05C0 | CCombatActionBase CCombatAction_GenericStrikeResponseKnockdownRecover CCombatAction_GenericStrikeResponseKnockdownRecoverBase CCreatureActionBase | none |
| 0x007F05F0 | CCombatAction_GenericStrikeResponseKnockdownRecover | none |
| 0x007F0660 | CCombatActionBase CCombatAction_GenericStrikeResponseKnockdownRecover CCombatAction_GenericStrikeResponseKnockdownRecoverBase CCreatureActionBase | none |
| 0x007F06B0 | CCombatActionBase CCombatAction_GenericStrikeResponseKnockdownRecoverBase | none |
| 0x007F06D0 | CCombatActionBase CCombatAction_GenericStrikeResponseKnockdownRecoverBase CCombatAction_GenericStrikeResponseKnockdownRecoverFromDeath | none |
| 0x00867AF0 | CCombatActionBase CCombatAction_GenericStrikeResponseKnockdownRecoverBase CSoundPair | none |
| 0x008A9610 | CCombatActionBase CCombatAction_FallStunned CCombatAction_RecoverFromStunned CCreatureActionBase CThingCreatureBase | none |
| 0x008AE1B0 | CCombatActionBase CCombatAction_GenericStrikeResponseKnockdownRecoverBase CCombatAction_RecoverFromStunned CCreatureActionBase | none |
| 0x008AE280 | CCombatActionBase CCombatAction_RecoverFromStunned | none |
| 0x008AE330 | CCombatActionBase CCombatAction_GenericStrikeResponseKnockdownRecoverBase CCombatAction_RecoverFromStunned CCreatureActionBase | none |
| 0x008DE650 | CCombatActionBase CCombatAction_GenericStrikeResponseKnockdownRecoverBase CCombatAction_RecoverFromStunned CCreatureActionBase CThingCreatureBase | CModeBase CModeStunned |
| 0x008E08C0 | CAnimFilterOfGroup CCombatAction_GenericStrikeResponseKnockdownRecover CCombatAction_GenericStrikeResponseKnockdownRecoverBase CModeStandBase CPhysicsObject CTCCreatureModeManager CThingAICreature CThingAnimatable CThingCreatureBase | CModeCreatureIsProjectile |

**New headers** (one class each):

- engine/CCombatAction_GenericStrikeResponseKnockdownRecover.h
- engine/CCombatAction_RecoverFromStunned.h

**Edited headers and new switches** (off by default, no change for a row that does not set them):

| Header | Switch | What it does | Rows that set it |
|---|---|---|---|
| engine/CCombatAction_GenericResponseToExplosion.h | FABLE_RETAIL_CCOMBATACTIONGENERICRESPONSETOEXPLOSION_CLASS_BODIES | the class with its members and the bodies that stand in the class | 0x00667450 |
| engine/CCombatAction_GenericStrikeResponseKnockdownRecoverBase.h | FABLE_RETAIL_CCOMBATACTION_KNOCKDOWNRECOVER_ALL_SLOTS | the other virtual functions of the class and its constructor | 0x00867AF0 |
| engine/CCombatAction_GenericStrikeResponseKnockdownRecoverFromDeath.h | FABLE_RETAIL_CCOMBATACTION_KNOCKDOWNRECOVERFROMDEATH_CLASS | the class with its base, its virtual functions and the bodies that stand in the class | 0x007F04C0 |
| engine/CTCDExplosion.h | FABLE_RETAIL_CDEFPOINTER_CEXPLOSIONDEF_RELEASE_SIZE_BODY | `Release` and the destructor of `CDefPointer<const CExplosionDef>` compiled for size, as their homes 0x004D6AD8 and 0x004D9A7F are | 0x00667450 |
| engine/CThingCreatureBase.h | FABLE_RETAIL_CTHINGCREATUREBASE_ISABLETORECOVERFROMSTUNNED | the declaration of `IsAbleToRecoverFromStunned` | 0x008DE650 |

**Where the bodies stand.** The five classes have their own source file, combat_action_generic_response.obj in both PDBs. Their constructors, `Clone` and small virtual functions stand in the objects of their users: tc_resurrection_item.obj, creature_modes.obj and thing_creature_base.obj. The linker of the Ego_r build folded the small ones, so Ego_r.pdb has them under their plain names with the decorated name of another function. Three rest on FableWin.pdb alone for their object: the constructors 0x007F05C0 (also expanded in another file, 0x008E08C0) and 0x008AE1B0 (also expanded in 0x008DE650), and the destructor 0x0066A670 (compiler-generated in both PDBs). Both PDBs have each of the other functions in the object file of a user, while the written functions of the class stand in the class's own object file; that proves that they are written in the class. So these bodies are in the shared headers, and the rows are thin rows of three files: 0x007F04C0 `CTCResurrectionItem::OnItemUsed`, 0x008A9610 `CGameScriptInterface::SetThingAsConscious` and 0x00667450 `CThingCreatureBase::ReactToGenericStrike`. They lose their local classes (not a plain rename).

**Compiler-generated functions.** Both PDBs mark the destructors and copy constructors of the five classes as compiler-generated; the headers do not declare them. The earlier view of the explosion class declared its destructor; it stays for the other users of the header.

**0x007F0630 becomes a member.** The row had a free function; it is `CCombatAction_GenericStrikeResponseKnockdownRecoverFromDeath::IsPreventingQuickAccessItemUsage() const`, slot 39 of the class table.

**0x0066A670 is the destructor of `CCombatAction_GenericResponseToExplosion`** (Ego_d.pdb and FableWin.pdb). Its bytes destroy the pointer at +0x114 and then the base; the row had a stand-in name from a music class. This row was also planned for C_HDRDECL_1, which has not been built; it leaves that kit and is in this one only.

**0x007F04C0 `OnItemUsed`** uses the shared headers of the creature, the particle emitter and the item definition. `CTCResurrectionItem` has no shared header and stays a class of the row.

**0x008E08C0 `Recover`** uses the shared headers of the creature, its physics component and its mode manager; gone are its local physics class with 45 stand-in slots and its own `CVectorMap` lookup. The two calls on the physics component are slots 40 and 44, `EnableNavigator` and `ReturnToDefaultInteractionFlags`.

**engine/CThingCreatureBase.h is changed by two kits.** C_AISTATE_6 and C_ACTION_12 both add a switch to it, off by default. Whichever lands second is built on the text of the first.

**Two copies cured in 0x00667450.** Its object at HEAD has copies of `CDefPointer<const CExplosionDef>::Release` (home 0x004D6AD8) and of the destructor (home 0x004D9A7F) that nothing refers to and that differ from Fable.exe, 27 bytes against 24. Seven rows are thin rows of this file now and would have taken them over. A switch in engine/CTCDExplosion.h compiles both for size, as engine/CDefPointer.h does for other classes; only 0x00667450 sets it.

**0x008E08C0** asks for the mode manager with the component number, `GetTC(TCI_ENTITY_MODE_MANAGER, &modes)`. The form without the number compiles to the same bytes, but it leaves an unused copy that differs from its home 0x005CC447.

**Tests.** One test changes, 0x0066A7B0 `Clone`: its row object holds the copy constructor 0x0066A7E0 now, so the test can no longer put its own function in its place. It records the callees of the copy constructor instead (the copy constructor of the base and the two calls that copy the pointer) and also compares the copied members. What it checked before it still checks.

**Comments.** The thin rows have new head comments. In 0x008DE650 the two functions of slots 13 and 14 are named as their landed rows have them.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse; better in 0x0066A5B0, 0x0066A7E0, 0x007F04C0, 0x007F05C0, 0x007F0640, 0x007F0660, 0x007F06D0, 0x00867AF0, 0x008AE1B0, 0x008AE330, 0x008DE650, 0x008E08C0.
- Slot names against the homes: all 3896 slots of the 6 class tables in the objects of the kit were read; the function at each address of Fable.exe has the same name in the table and in its own row (0 others, 0 slots without a row).
- No used copy in the objects of the 24 compiled rows differs from its home, the landed rows that run with the kit included.

## 3. Open work

`NCreatureMode::CModeStunned` and `CModeCreatureIsProjectile` have no shared header; the rows 0x008DE650 and 0x008E08C0 keep a class of their own for them.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 24.
- Behaviour tests (`logs/kit_tests.log`): 24 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 24 rows pass, 0 stop.
- Call targets (step 4c): C_ACTION_12: 119 references, 0 BAD, 0 BAD VALUE, 0 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
- Row data (step 4d): C_ACTION_12: 24 rows read, 2 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 24 row objects, 0 clashes; 18 new self names, 20 identical pick-any copies elsewhere, 0 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 0; NONAME lines 0.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_ACTION_12 renamed homes 12 call sites 4 groups to look at 0
- Local classes (`local_models.py`): 24 sources, 0 new models, OK.
- Access letters against the PDBs (`access.py`): 278 names, 0 wrong.
- Header text (`hdreq.py`): 5 edited and 2 new headers, 3414 including rows; the text after the preprocessor changes in 0 rows outside the kit.
- The rows built are the rows claimed: 24.
- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): passed on this build (`logs/precheck.log`, last line).
- **Selection change (step 7d).** 17 homes, 0x0066A5B0, 0x0066A650, 0x0066A660, 0x0066A670, 0x0066A730, 0x0066A7B0, 0x0066A7E0, 0x007F05C0, 0x007F05E0, 0x007F05F0, 0x007F0630, 0x007F0660, 0x007F06B0, 0x007F06D0, 0x008AE1B0, 0x008AE280, 0x008AE330, go from strong to pick-any: 4 deleting destructors, 13 with the reason in HOME_CHANGE.tsv (0x0066A5B0, 0x0066A650, 0x0066A660, 0x0066A670, 0x0066A7B0, 0x0066A7E0, 0x007F05C0, 0x007F05E0, 0x007F0630, 0x007F0660, 0x007F06D0, 0x008AE1B0, 0x008AE330).
- Full gate, all steps, on this stage: GATES_PASS on 8d662aed51 (`logs/land_check.log`).

## Landing

- Queue subject: land: the recover actions and the explosion response of creatures write whole class tables, 24 rows
- Body: The rows of the knock-down recover actions, of the recover action after a stun and of the response to an explosion use the shared headers of their classes. Their five class tables have the 81 slots of Fable.exe.
