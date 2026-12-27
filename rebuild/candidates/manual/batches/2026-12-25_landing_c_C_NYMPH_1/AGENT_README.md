# C_NYMPH_1: the class tables of the Nymph's three teleport actions are whole

Account C link-first kit, from A's list of wrong and short class tables (group ACTION). No function changes: every row's own bytes are Fable.exe's before and after.

## 1. What changes

9 rows. 6 functions take another name; the others keep theirs and only call by better names. Shared headers: 1 edited, 2 new; see below.

**Own names.** The names are shortened (no `class`, no allocator); the exact spellings are in logs/C_NYMPH_1.tsv.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x008CA7C0 | `CCreatureAction_NymphTeleportLimboBase::CCreatureAction_NymphTeleportLimboBase(CThingCr...` | `CCreatureAction_NymphTeleportLimboBase::CCreatureAction_NymphTeleportLimboBase(CThingCreatureBase &, CThingCreatureBase &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008CA860 | `CCreatureAction_NymphTeleportOutOfLimbo::CCreatureAction_NymphTeleportOutOfLimbo(CThing...` | `CCreatureAction_NymphTeleportOutOfLimbo::CCreatureAction_NymphTeleportOutOfLimbo(CThingCreatureBase &, C3DVector const *)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008CA960 | `void * CCreatureAction_NymphTeleportLimboBase_scalar_deleting_destructor(CCreatureActio...` | `void * CCreatureAction_NymphTeleportLimboBase::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008CA9C0 | `void * CCreatureAction_NymphTeleportIntoLimbo_scalar_deleting_destructor(CCreatureActio...` | `void * CCreatureAction_NymphTeleportIntoLimbo::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008CA9E0 | `void * CCreatureAction_NymphTeleportOutOfLimbo_scalar_deleting_destructor(CCreatureActi...` | `void * CCreatureAction_NymphTeleportOutOfLimbo::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008CAB70 | `CCombatActionBase * CCreatureAction_NymphTeleportIntoLimbo::Clone(void)` | `CCreatureActionBase * CCreatureAction_NymphTeleportIntoLimbo::Clone(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |

**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe (calls to the rows above not repeated):

| Target | Name | Rows |
|---|---|---|
| 0x00857F30 | `CCombatActionBase::CCombatActionBase(CThingCreatureBase &, CThing &, long, CSoundPair const &)` | 0x008CA7C0 |

**Not a plain rename.** The rows wrote the class tables of three actions of the Nymph with too few slots, because each row had its own small copy of the class. The kit writes each table whole, with the length read in Fable.exe.

**Tables, slots before and after.** "Wrong slots" are the ones whose function has no home under the name in the table, or another home than Fable.exe's.

| Table | Class | Slots at HEAD | Wrong slots at HEAD | Slots now, as in Fable.exe | Rows that wrote it at HEAD |
|---|---|---|---|---|---|
| 0x01282754 | CCreatureAction_NymphTeleportLimboBase | 1 | 1 | 82 | 0x008CA780 0x008CA7C0 |
| 0x012828A4 | CCreatureAction_NymphTeleportIntoLimbo | 1 | 1 | 82 | 0x008CA800 0x008CAB70 |
| 0x01282A04 | CCreatureAction_NymphTeleportOutOfLimbo | 1 | 1 | 82 | 0x008CA860 0x008CAAD0 |

**One file for the constructors.** Ego_r.pdb and FableWin.pdb have the four constructors in one object file, combat_action_nymph.obj, and the first one stands before its users in the order of functions written out of line. So the row 0x008CA780 holds all four, and the compiler expands the first one in 0x008CA800 and 0x008CA860, as in Fable.exe. 0x008CA7C0, 0x008CA800, 0x008CA860 and the three deleting destructors include that file and add no code. The homes of the four constructors stay strong.

**One home goes from strong to pick-any** (HOME_CHANGE.tsv, on A's list): 0x008CAAD0, the copy constructor of CCreatureAction_NymphTeleportOutOfLimbo. Both PDBs mark it as made by the compiler, which is the reason; the row wrote it by hand. The body calls the copy constructor of CCombatActionBase, 0x0062F3B0, stores the class table 0x01282A04 and copies NewPos at +0x114. Its one call in Fable.exe is at 0x008CAAB7 in Clone 0x008CAAA0. In the class now, CCreatureAction_NymphTeleportLimboBase stands between it and CCombatActionBase, and its last member is the C3DVector NewPos, as in both PDBs; the row at HEAD had neither.

**Renamed homes.** All new names are in the PDBs:

| Row | Name before | Name now |
|---|---|---|
| 0x008CA7C0 | `??0CCreatureAction_NymphTeleportLimboBase@@QAE@PAVCThingCreatureBase@@PAVCThing@@@Z` | `??0CCreatureAction_NymphTeleportLimboBase@@QAE@AAVCThingCreatureBase@@0@Z` |
| 0x008CA860 | `??0CCreatureAction_NymphTeleportOutOfLimbo@@QAE@PAVCThingCreatureBase@@PBVC3DVector@@@Z` | `??0CCreatureAction_NymphTeleportOutOfLimbo@@QAE@AAVCThingCreatureBase@@PBVC3DVector@@@Z` |
| 0x008CAB70 | `?Clone@CCreatureAction_NymphTeleportIntoLimbo@@QAEPAVCCombatActionBase@@XZ` | `?Clone@CCreatureAction_NymphTeleportIntoLimbo@@UBEPAVCCreatureActionBase@@XZ` |
| 0x008CA960 | `?CCreatureAction_NymphTeleportLimboBase_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_NymphTeleportLimboBase@@HI@Z` | `??_GCCreatureAction_NymphTeleportLimboBase@@UAEPAXI@Z` |
| 0x008CA9C0 | `?CCreatureAction_NymphTeleportIntoLimbo_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_NymphTeleportIntoLimbo@@HI@Z` | `??_GCCreatureAction_NymphTeleportIntoLimbo@@UAEPAXI@Z` |
| 0x008CA9E0 | `?CCreatureAction_NymphTeleportOutOfLimbo_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_NymphTeleportOutOfLimbo@@HI@Z` | `??_GCCreatureAction_NymphTeleportOutOfLimbo@@UAEPAXI@Z` |

**Local classes replaced by shared headers:**

| Row | Local classes at HEAD that are gone | Local classes that stay |
|---|---|---|
| 0x008CA780 | CCombatActionBase CCreatureAction_NymphTeleportLimboBase CSoundPair | none |
| 0x008CA7C0 | CCombatActionBase CCreatureAction_NymphTeleportLimboBase CSoundPair | none |
| 0x008CA800 | CCombatActionBase CCreatureAction_NymphTeleportIntoLimbo CSoundPair | none |
| 0x008CA860 | C3DVector CCombatActionBase CCreatureAction_NymphTeleportOutOfLimbo CSoundPair | none |
| 0x008CA960 | CCombatActionBase CCreatureAction_NymphTeleportLimboBase | none |
| 0x008CA9C0 | CCombatActionBase CCreatureAction_NymphTeleportIntoLimbo | none |
| 0x008CA9E0 | CCombatActionBase CCreatureAction_NymphTeleportOutOfLimbo | none |
| 0x008CAAD0 | CCombatActionBase CCreatureAction_NymphTeleportOutOfLimbo | none |
| 0x008CAB70 | CCombatActionBase CCreatureAction_NymphTeleportIntoLimbo | none |

**Headers.** New: engine/CCreatureAction_NymphTeleportIntoLimbo.h and engine/CCreatureAction_NymphTeleportOutOfLimbo.h. Edited: engine/CCreatureAction_NymphTeleportLimboBase.h declares the two constructors of the class behind the new switch FABLE_RETAIL_CCREATUREACTION_NYMPHTELEPORTLIMBOBASE_CONSTRUCTORS, off by default, so no other row changes.

**Right name against the old home name.** 0x008CA7C0 calls the constructor 0x00857F30 of CCombatActionBase by its PDB name, `??0CCombatActionBase@@QAE@AAVCThingCreatureBase@@AAVCThing@@JABVCSoundPair@@@Z`. That home has an old name until C_SIG_4.

**Tests.** No test changes. Every row's test was run with the new text and passes.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse; better in 0x008CA780, 0x008CA7C0, 0x008CA800, 0x008CA860, 0x008CAAD0, 0x008CAB70.
- No used copy in the kit's objects differs from its home.

## 3. Open work

- Called by the right name here, while the row of the home still has another name: 0x00857F30.
- Rows outside the kit that still call one of these functions by another name (target: rows): 0x00857F30: 12 rows.
- The home 0x00857F30 keeps its old name until C_SIG_4.
- The other tables of the group ACTION are in the C_ACTION kits, C_SUMMONER_1, C_KRAKEN_1 and in the kits of the other builders.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 9.
- Behaviour tests (`logs/kit_tests.log`): 9 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 9 rows pass, 0 stop.
- Call targets (step 4c): C_NYMPH_1: 24 references, 0 BAD, 0 BAD VALUE, 1 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
- Row data (step 4d): C_NYMPH_1: 9 rows read, 1 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 9 row objects, 0 clashes; 7 new self names, 4 identical pick-any copies elsewhere, 0 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 0; NONAME lines 0.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_NYMPH_1 renamed homes 6 call sites 0 groups to look at 0
- Local classes (`local_models.py`): 9 sources, 0 new models, OK.
- Access letters against the PDBs (`access.py`): 114 names, 0 wrong.
- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): passed on this build (`logs/precheck.log`, last line).
- **Selection change (step 7d).** 4 homes, 0x008CA960, 0x008CA9C0, 0x008CA9E0, 0x008CAAD0, go from strong to pick-any: 3 deleting destructors, 1 with the reason in HOME_CHANGE.tsv (0x008CAAD0).
- Full gate, all steps, on this stage: GATES_PASS on f418dcd386 (`logs/land_check.log`).

## Landing

- Queue subject: land: the Nymph's teleport actions have whole class tables and one file for their constructors
- Body: The rows of these three actions wrote class tables with one slot of 82, each with its own copy of the class. The classes come from shared headers now, and the four constructors stand in one file as in the game. 6 functions get their PDB names. No function changes.
