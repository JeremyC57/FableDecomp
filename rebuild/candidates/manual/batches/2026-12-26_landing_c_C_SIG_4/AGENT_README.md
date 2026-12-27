# C_SIG_4: the constructors of the combat action base take the signatures of the PDBs, 21 rows

Account C link-first kit, from A's list of wrong and short class tables. No function changes: every row's own bytes are Fable.exe's before and after.

## 1. What changes

21 rows. 10 functions take another name; the others keep theirs and only call by better names. Shared headers: 8 edited, 1 new; see below.

**Own names.** The names are shortened (no `class`, no allocator); the exact spellings are in logs/C_SIG_4.tsv.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x0066A760 | `void * CCombatAction_GenericResponseToDrain_scalar_deleting_destructor(CCombatAction_Ge...` | `void * CCombatAction_GenericResponseToDrain::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0066A880 | `CCombatActionBase * CCombatAction_GenericResponseToDrain::Clone(void)` | `CCreatureActionBase * CCombatAction_GenericResponseToDrain::Clone(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00693DC0 | `CCreatureActionBase::CCreatureActionBase(long, long)` | `CCreatureActionBase::CCreatureActionBase(long, long)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008561C0 | `void CCombatActionBase::ResetStrikeState(void)` | `void CCombatActionBase::ClearCombatActionVariables(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00857E40 | `CCombatActionBase::CCombatActionBase(CThingCreatureBase *)` | `CCombatActionBase::CCombatActionBase(long)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00857F30 | `CCombatActionBase::CCombatActionBase(CThingCreatureBase *, CThing *, long, CSoundPair c...` | `CCombatActionBase::CCombatActionBase(CThingCreatureBase &, CThing &, long, CSoundPair const &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00880080 | `void * CCombatAction_KickThingOnGround_scalar_deleting_destructor(CCombatAction_KickThi...` | `void * CCombatAction_KickThingOnGround::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008800A0 | `void * CCombatAction_StabThing_scalar_deleting_destructor(CCombatAction_StabThing *, in...` | `void * CCombatAction_StabThing::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008CBCA0 | `CCreatureAction_SummonerFlameSlice::CCreatureAction_SummonerFlameSlice(CThingCreatureBa...` | `CCreatureAction_SummonerFlameSlice::CCreatureAction_SummonerFlameSlice(CThingCreatureBase &, CThing &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00962920 | `CCreatureAction_IceTrollIcicleAttack::CCreatureAction_IceTrollIcicleAttack(CThingCreatu...` | `CCreatureAction_IceTrollIcicleAttack::CCreatureAction_IceTrollIcicleAttack(CThingCreatureBase &, CThing &)` | FableWin.pdb, Ego_d.pdb |

**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe (calls to the rows above not repeated):

| Target | Name | Rows |
|---|---|---|
| 0x00693030 | `void CCreatureActionBase::SetAnimation(CAnimationEntry const &, float, float)` | 0x00857520 |
| 0x01237F1C | `const CIntelligentPointer<CThing const>::`vftable'` | 0x00857E40, 0x00857F30, 0x00858030 |
| 0x01238C6C | `const CIntelligentPointer<CThing>::`vftable'` | 0x00693DC0, 0x00857E40, 0x00857F30, 0x00858030 |
| 0x0123E7D8 | `const CIntelligentPointer<CThingCreatureBase>::`vftable'` | 0x00693DC0 |
| 0x013BA8B4 | `long CCreatureActionBase::StaticCurrentActionID` | 0x00693DC0 |

**Not a plain rename.** The homes 0x00857F30 and 0x00857E40 and some of their callers had a parameter list that no PDB has, while the kits landed before this one already call them by the right name. Most rows here also wrote small local classes with a short class table. A call through a missing slot would read the bytes behind the table. The kit has 21 rows.

**Class tables, slots before and after.** The length was read in Fable.exe. "Wrong slots" are the ones whose function has no home under the name in the table, or another home than Fable.exe's.

| Table | Class | Slots in Fable.exe | Slots at HEAD | Wrong slots at HEAD | Slots now | Wrong slots now | Rows |
|---|---|---|---|---|---|---|---|
| 0x01237F1C | `CIntelligentPointer<const CThing>` | 1 | 1, 2 | 0, 2 | 1 | 0 | 0x00857E40 0x00857F30 0x00858030 0x009621F0 |
| 0x01238C6C | `CIntelligentPointer<CThing>` | 1 | 1 | 0, 1 | 1 | 0 | 0x00693DC0 0x00857E40 0x00857F30 0x00858030 0x008CBCA0 |
| 0x0123E7D8 | `CIntelligentPointer<CThingCreatureBase>` | 1 | 1 | 1 | 1 | 0 | 0x00693DC0 |
| 0x01259E44 | `CCombatActionBase` | 81 | 1 | 1 | 81 | 0 | 0x00857E40 0x00857F30 0x00858030 |
| 0x0125B024 | `CCombatAction_GenericResponseToDrain` | 81 | 1 | 1 | 81 | 0 | 0x0066A690 0x0066A760 0x0066A880 |
| 0x01264214 | `CCreatureAction_SummonerFlameSlice` | 81 | 1 | 1 | 81 | 0 | 0x008CBCA0 |
| 0x01277D3C | `CCombatAction_KickThingOnGround` | 81 | 1 | 1 | 81 | 0 | 0x0087FD20 0x00880080 0x00880120 |
| 0x01277E84 | `CCombatAction_StabThing` | 83 | 1 | 1 | 83 | 0 | 0x0087FDF0 0x008800A0 0x008801C0 |
| 0x012880E4 | `CCombatAction_FallStunned` | 81 | 1 | 1 | 81 | 0 | 0x008EDA90 |
| 0x012960C4 | `CCreatureAction_IceTrollIcicleAttack` | 81 | 1, 13 | 1, 13 | 13, 81 | 0, 13 | 0x009621F0 0x00962920 |

**Renamed homes.** 10 homes change their name. All new names are in the PDBs.

| Row | Name before | Name now |
|---|---|---|
| 0x00693DC0 | `??0CCreatureActionBase@@QAE@JJ@Z` | `??0CCreatureActionBase@@IAE@JJ@Z` |
| 0x00857E40 | `??0CCombatActionBase@@QAE@PAVCThingCreatureBase@@@Z` | `??0CCombatActionBase@@IAE@J@Z` |
| 0x00857F30 | `??0CCombatActionBase@@QAE@PAVCThingCreatureBase@@PAVCThing@@JABVCSoundPair@@@Z` | `??0CCombatActionBase@@QAE@AAVCThingCreatureBase@@AAVCThing@@JABVCSoundPair@@@Z` |
| 0x008CBCA0 | `??0CCreatureAction_SummonerFlameSlice@@QAE@PAVCThingCreatureBase@@PAVCThing@@@Z` | `??0CCreatureAction_SummonerFlameSlice@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z` |
| 0x0066A880 | `?Clone@CCombatAction_GenericResponseToDrain@@QAEPAVCCombatActionBase@@XZ` | `?Clone@CCombatAction_GenericResponseToDrain@@UBEPAVCCreatureActionBase@@XZ` |
| 0x0066A760 | `?CCombatAction_GenericResponseToDrain_scalar_deleting_destructor@@YIPAXPAVCCombatAction_GenericResponseToDrain@@HI@Z` | `??_GCCombatAction_GenericResponseToDrain@@UAEPAXI@Z` |
| 0x00880080 | `?CCombatAction_KickThingOnGround_scalar_deleting_destructor@@YIPAXPAVCCombatAction_KickThingOnGround@@HI@Z` | `??_GCCombatAction_KickThingOnGround@@UAEPAXI@Z` |
| 0x008800A0 | `?CCombatAction_StabThing_scalar_deleting_destructor@@YIPAXPAVCCombatAction_StabThing@@HI@Z` | `??_GCCombatAction_StabThing@@UAEPAXI@Z` |
| 0x00962920 | `??0CCreatureAction_IceTrollIcicleAttack@@QAE@PAVCThingCreatureBase@@PAVCThing@@@Z` | `??0CCreatureAction_IceTrollIcicleAttack@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z` |
| 0x008561C0 | `?ResetStrikeState@CCombatActionBase@@QAEXXZ` | `?ClearCombatActionVariables@CCombatActionBase@@IAEXXZ` |

**Deleting destructors.** 3 homes of slot 0 had a made-up name and a hand-written body. The compiler writes this function beside the class table, and the file of another row of the class, mostly the constructor's, emits it now byte for byte as in Fable.exe. So each of these rows is a thin row of that file, without code of its own: 0x0066A760 0x00880080 0x008800A0. The gate does not ask a HOME_CHANGE line for a deleting destructor.

**Local classes replaced by shared headers.** These rows wrote their own copies of classes that have a shared header, or that more than one row needs.

| Row | Local classes at HEAD that are gone | Local classes that stay |
|---|---|---|
| 0x0066A690 | CCombatActionBase CCombatAction_GenericResponseToDrain CSoundPair | none |
| 0x0066A760 | CCombatActionBase CCombatAction_GenericResponseToDrain | none |
| 0x0066A880 | CCombatActionBase CCombatAction_GenericResponseToDrain | none |
| 0x00693DC0 | CBaseIntelligentPointer CIntelligentPointer_CThing CIntelligentPointer_CThingCreatureBase | CActionEventPointer CActionVector CAnimationEntry CAnimationEntryPointer CCreatureActionBase CCutSceneEventMap CCutSceneEventNode CEndStorage CSoundPair |
| 0x0074DAC0 | CCombatActionBase CCreatureAction_RiseUp CSoundPair | none |
| 0x008561C0 | CCombatActionBase | none |
| 0x00857E40 | CAnimationVector CBaseIntelligentPointer CCombatActionBase CConstIntelligentPointer CCreatureActionBase CDefPointer CEndOfStorage CIntelligentPointer CStrikeEventList CStrikeEventNode | none |
| 0x00857F30 | CAnimationVector CBaseIntelligentPointer CCombatActionBase CConstIntelligentPointer CCreatureActionBase CDefPointer CEndOfStorage CIntelligentPointer CSoundPair CStrikeEventList CStrikeEventNode | none |
| 0x00858030 | CAnimationVector CBaseIntelligentPointer CCombatActionBase CConstIntelligentPointer CCreatureActionBase CDefPointer CEndOfStorage CIntelligentPointer CSoundPair CStrikeEventList CStrikeEventNode | none |
| 0x0087FD20 | CCombatActionBase CCombatAction_KickThingOnGround CSoundPair CThing CThingCreatureBase CThingPhysics | none |
| 0x0087FDF0 | CCombatActionBase CCombatAction_StabThing CSoundPair | none |
| 0x00880080 | CCombatActionBase CCombatAction_KickThingOnGround | none |
| 0x008800A0 | CCombatActionBase CCombatAction_StabThing | none |
| 0x00880120 | CCombatActionBase CCombatAction_KickThingOnGround | none |
| 0x008801C0 | CCombatActionBase CCombatAction_StabThing | none |
| 0x008CBCA0 | CCombatActionBase CCreatureAction_SummonerFlameSlice CSoundPair | none |
| 0x008EDA90 | CBasicString CCharString CCharStringData CCombatActionBase CCombatAction_FallStunned CSoundPair CThing CThingCreatureBase | none |
| 0x008F4D00 | CCombatActionBase CCreatureAction_DragonFlight CSoundPair | none |
| 0x00962920 | CCombatActionBase CCreatureAction_IceTrollIcicleAttack CSoundPair | none |

**New headers** (one class each):

- engine/CCombatAction_FallStunned.h

**Edited headers and new switches** (off by default, no change for a row that does not set them):

| Header | Switch | What it does | Rows that set it |
|---|---|---|---|
| engine/CCombatActionBase.h | FABLE_RETAIL_CCOMBATACTIONBASE_CLEARCOMBATACTIONVARIABLES | the declaration of `ClearCombatActionVariables` 0x008561C0 | 0x008561C0 0x00857E40 0x00857F30 0x00858030 |
| engine/CCombatAction_GenericResponseToDrain.h | FABLE_RETAIL_VT_CCOMBATACTION_GENERICRESPONSETODRAIN | the own virtual functions of slots 12 and 47 | 0x0066A690 0x0066A880 |
| engine/CCombatAction_KickThingOnGround.h | FABLE_RETAIL_CCOMBATACTION_KICKTHINGONGROUND_COPY_CTOR | the copy constructor 0x00880120; a declaration only | 0x00880120 |
| engine/CCombatAction_KickThingOnGround.h | FABLE_RETAIL_CCOMBATACTION_KICKTHINGONGROUND_VECTOR_MEMBERS | the members `MoveToPos` and `Movement` in their own type; same offsets | 0x0087FD20 0x00880120 |
| engine/CCombatAction_StabThing.h | FABLE_RETAIL_CCOMBATACTION_STABTHING_COPY_CTOR | the copy constructor 0x008801C0; a declaration only | 0x008801C0 |
| engine/CCreatureActionBase.h | FABLE_RETAIL_CCREATUREACTIONBASE_PRIORITYCTOR | the protected constructor 0x00693DC0 from group and priority; a declaration only | 0x008561C0 0x00857E40 0x00857F30 0x00858030 |
| engine/CCreatureAction_DragonFlight.h | FABLE_RETAIL_CCREATUREACTION_DRAGONFLIGHT_TARGETCTOR | the constructor 0x008F4D00 from owner, target and animation name; a declaration only | 0x008F4D00 |
| engine/CCreatureAction_IceTrollIcicleAttack.h | FABLE_RETAIL_CCREATUREACTION_ICETROLLICICLEATTACK_CONSTRUCTORS | the constructor 0x00962920 with its body, in the class | 0x00962920 |
| engine/CCreatureAction_SummonerFlameSlice.h | FABLE_RETAIL_CCREATUREACTION_SUMMONERFLAMESLICE_TARGETCTOR | the constructor 0x008CBCA0 with a target; a declaration only | 0x008CBCA0 |

**0x00857E40 is `CCombatActionBase::CCombatActionBase(long)`, protected** (Ego_r.pdb 0x00838AC0, FableWin.pdb 0x02823960). At HEAD the parameter was a `CThingCreatureBase*`. The body passes it on as the priority: `CCreatureActionBase(100, priority)` 0x00693DC0, the only call of that function in Fable.exe. 0x00693DC0 is protected too (Ego_r.pdb 0x0051B460, FableWin.pdb 0x01DB5CB0) and was public at HEAD.

**0x00857F30 is `CCombatActionBase(CThingCreatureBase&, CThing&, long, const CSoundPair&)`** in both PDBs. 0x00857E40, 0x00857F30 and the copy constructor 0x00858030 use engine/CCombatActionBase.h in place of three class models of their own. 0x00858030 does not set the byte +0xE0 `HasResetMeleeCombatAbilityEffects`; the other two do. The last two landed callers with the old pointer spelling, the constructors of `CCreatureAction_RiseUp` 0x0074DAC0 and `CCreatureAction_DragonFlight` 0x008F4D00, are rows of this kit and stand on the shared headers now (measured: every landed row that calls 0x00857E40, 0x00857F30 or 0x00858030 was compiled and the name at the call site read); the member of RiseUp has its PDB name `FaceTarget`.

**0x008561C0 is `CCombatActionBase::ClearCombatActionVariables()`, protected** (Ego_r.pdb 0x00836320, FableWin.pdb 0x02823F10, Ego_d.pdb). It had landed under the descriptive name `ResetStrikeState`, and its four callers, all rows of this kit, used two more: 0x00857E40, 0x00857F30 and 0x00858030 `InitialiseStrikeState`, 0x00857520 `ResetCombatState`. Proof: in FableWin.exe the constructor 0x02823AE0, which is 0x00857F30 here, calls this function last, as Fable.exe does; Ego_r.exe has the same stores expanded at the end of its constructor 0x00838C40, 0x14 higher because its base class is larger. The row uses engine/CCombatActionBase.h now in place of a class of its own.

**0x00962920, the constructor of `CCreatureAction_IceTrollIcicleAttack`, becomes pick-any** (`HOME_CHANGE.tsv`, on the MAY list). It is a function of the class body: in FableWin.pdb it stands directly behind `Update`, in Fable.exe behind 0x009627C0 and before the functions made on demand (0x00962960 to 0x00962A60). Nothing refers to it. 0x009621F0 has it expanded from 0x0096236E to the table store at 0x0096238A, with the same call of 0x00857F30 and the same 0x96. The third store of the table, 0x00962A52, is the copy constructor in `Clone` 0x00962A30.

**Four landed rows run with the kit without a change of their own.** 0x008F55E0, 0x008F55F0, 0x008F5600 and 0x008F5610, four small functions of `CCreatureAction_DragonFlight`, include engine/CCreatureAction_DragonFlight.h. The switch adds three lines to that header, so the size checks below it, whose names hold the line number, read differently. Nothing else changes for them. They are compiled and tested with the kit, so the checks below count 25 rows, not 21.

**Callers of the renamed homes.** `callkit.py` names nine groups to look at. They are callers for which the census holds no name (`NO PAIR`, `NO CENSUS ENTRY`); therefore the calls of 0x00857E40, 0x00857F30 and 0x00858030 were read from the compiled objects, as said above. One is a wrong name that is older than this kit: 0x008F2AE0 calls 0x00857520 `CCombatActionBase::Initialise()` as `CCreatureAction_Base_Initialise`. The kit does not change the name of 0x00857520.

**Tests.** Three tests change: 0x008EDA90 (`CCombatAction_FallStunned`). It links the object of the row, and the class table in it now names all 81 virtual functions; those that the test does not call are traps that end it with FAIL. The base constructor in it takes references, as in the PDBs. It checks the same as before. The tests of 0x008561C0 and 0x00857520 only take the new name.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse; better in 0x0066A690, 0x0066A880, 0x00693DC0, 0x00857E40, 0x00857F30, 0x00858030, 0x0087FD20, 0x0087FDF0, 0x00880120, 0x008801C0, 0x008CBCA0, 0x008EDA90, 0x00962920; wrong as at HEAD in 0x009621F0.
- Slot names against the homes: all 1476 slots of the 13 class tables in the objects of the kit were read; the function at each address of Fable.exe has the same name in the table and in its own row (13 others, 0 slots without a row).
- No used copy in the kit's objects differs from its home.

## 3. Open work

- Rows outside the kit that still call one of these functions by another name (target: rows): 0x00693030: 0x00856AC0; 0x01237F1C: 28 rows; 0x01238C6C: 65 rows; 0x0123E7D8: 40 rows; 0x013BA8B4: 0x00693B30, 0x00693C70.
The class table 0x012960C4 of 0x009621F0 `CCreatureAction_IceTrollIcicleAttack::Update` stays as short as at HEAD: on the shared header the function still differs from Fable.exe in all four forms that were tried (another register order at the distance test, and the output object of the brain is passed and destroyed in another place). The table is written whole by 0x00962920. The 13 slot names that differ from the name of the function's own row (section 2) all stand in this copy of the table, as at HEAD; no other table of the kit has one. Two callee names in 0x00857520 keep a landed spelling that differs from the PDBs, as at HEAD: 0x00693030 and 0x00734570.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 25.
- Behaviour tests (`logs/kit_tests.log`): 25 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 25 rows pass, 0 stop.
- Call targets (step 4c): C_SIG_4: 164 references, 0 BAD, 0 BAD VALUE, 2 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
- Row data (step 4d): C_SIG_4: 25 rows read, 6 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 25 row objects, 0 clashes; 13 new self names, 4 identical pick-any copies elsewhere, 0 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 0; NONAME lines 0.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_SIG_4 renamed homes 13 call sites 675 groups to look at 9
- Local classes (`local_models.py`): 21 sources, 0 new models, OK.
- Access letters against the PDBs (`access.py`): 352 names, 0 wrong.
- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): passed on this build (`logs/precheck.log`, last line).
- **Selection change (step 7d).** 4 homes, 0x0066A760, 0x00880080, 0x008800A0, 0x00962920, go from strong to pick-any: 3 deleting destructors, 1 with the reason in HOME_CHANGE.tsv (0x00962920).
- Full gate, all steps, on this stage: GATES_PASS on 911ca25545 (`logs/land_check.log`).

## Landing

- Queue subject: land: the constructors of the combat action base take the signatures of the PDBs, 21 rows
- Body: CCombatActionBase had landed with pointers where Ego_r.pdb and FableWin.pdb have references, and its constructor from a priority with a wrong parameter. These constructors, the one below them in CCreatureActionBase and the combat actions GenericResponseToDrain, KickThingOnGround, StabThing and FallStunned now stand on the shared headers, and their class tables have all slots of Fable.exe.
