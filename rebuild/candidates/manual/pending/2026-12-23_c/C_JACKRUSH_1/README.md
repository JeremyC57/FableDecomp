# C_JACKRUSH_1: The class table of CCombatAction_StrikeResponseJackOfBladesIntoRush has its 81 functions under their real names

Account C link-first kit, from A's list of wrong class tables. No function changes: every row's own bytes are Fable.exe's before and after.

## 1. What changes

6 rows. 5 functions take another name; the others keep theirs and only call by better names. Shared headers: 1 edited, 0 new; see below.

**Own names.** The names are shortened (no `class`, no allocator); the exact spellings are in logs/C_JACKRUSH_1.tsv.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x008C3A70 | `bool CCombatAction_StrikeResponseJackOfBladesIntoRush_IsToEvadeAllHits(void)` | `bool CCombatAction_StrikeResponseJackOfBladesIntoRush::IsToEvadeAllHits(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008C3A80 | `bool CCombatAction_StrikeResponseJackOfBladesIntoRush_IsToUseRotationInAnimation(void)` | `bool CCombatAction_StrikeResponseJackOfBladesIntoRush::IsToUseRotationInAnimation(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008C3A90 | `bool CCombatAction_StrikeResponseJackOfBladesIntoRush_IsToCauseRecoil(void)` | `bool CCombatAction_StrikeResponseJackOfBladesIntoRush::IsToCauseRecoil(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008C3B10 | `void * CCombatAction_StrikeResponseJackOfBladesIntoRush_scalar_deleting_destructor(CCom...` | `void * CCombatAction_StrikeResponseJackOfBladesIntoRush::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008C3C10 | `CBase_006f83c0 * CCombatAction_StrikeResponseJackOfBladesIntoRush::Clone(void)` | `CCreatureActionBase * CCombatAction_StrikeResponseJackOfBladesIntoRush::Clone(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |

**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe (calls to the rows above not repeated):

| Target | Name | Rows |
|---|---|---|
| 0x006F83C0 | `CCombatAction_GenericStrikeResponseBase::CCombatAction_GenericStrikeResponseBase(CCombatAction_GenericStrikeResponseB...` | 0x008C3C10 |

**Not a plain rename.** 0x008C2530 (the constructor) and 0x008C3C10 (Clone) wrote local classes with one virtual function. So their objects held the class table 0x012808EC with 1 slot in place of 81. They take the shared headers now. 0x008C3A70, 0x008C3A80 and 0x008C3A90 were free functions with made-up names; they are functions of the class and stand in the table. 0x008C3B10, slot 0 of the table, was landed as a free function under a made-up name; the compiler writes it with the table, so it is a thin row of 0x008C2530 now, with the same bytes.

**Tables, before and after.** 1 table, read in Fable.exe up to the next word that is no code address.

| Table | Class | Slots in Fable.exe | Rows whose object has it right now and had not at HEAD | Name or state at HEAD |
|---|---|---|---|---|
| 0x012808EC | `CCombatAction_StrikeResponseJackOfBladesIntoRush` | 81 | 0x008C2530 0x008C3C10 | wrong or short |

**Local classes replaced by the shared headers.**

| Row | Local classes at HEAD that are gone |
|---|---|
| 0x008C2530 | CCombatAction_GenericStrikeResponseBase CCombatAction_StrikeResponseJackOfBladesIntoRush |
| 0x008C3C10 | CBase_006f83c0 CCombatAction_StrikeResponseJackOfBladesIntoRush |

**Names of the kit's own rows.** All new names are in the PDBs.

| Row | Name before | Name now |
|---|---|---|
| 0x008C3A70 | `?CCombatAction_StrikeResponseJackOfBladesIntoRush_IsToEvadeAllHits@@YI_NXZ` | `?IsToEvadeAllHits@CCombatAction_StrikeResponseJackOfBladesIntoRush@@UBE_NXZ` |
| 0x008C3A80 | `?CCombatAction_StrikeResponseJackOfBladesIntoRush_IsToUseRotationInAnimation@@YI_NXZ` | `?IsToUseRotationInAnimation@CCombatAction_StrikeResponseJackOfBladesIntoRush@@UBE_NXZ` |
| 0x008C3A90 | `?CCombatAction_StrikeResponseJackOfBladesIntoRush_IsToCauseRecoil@@YI_NXZ` | `?IsToCauseRecoil@CCombatAction_StrikeResponseJackOfBladesIntoRush@@UBE_NXZ` |
| 0x008C3C10 | `?Clone@CCombatAction_StrikeResponseJackOfBladesIntoRush@@QAEPAUCBase_006f83c0@@XZ` | `?Clone@CCombatAction_StrikeResponseJackOfBladesIntoRush@@EBEPAVCCreatureActionBase@@XZ` |
| 0x008C3B10 | `?CCombatAction_StrikeResponseJackOfBladesIntoRush_scalar_deleting_destructor@@YIPAXPAVCCombatAction_StrikeResponseJackOfBladesIntoRush@@HI@Z` | `??_GCCombatAction_StrikeResponseJackOfBladesIntoRush@@UAEPAXI@Z` |

0x008C3C10 calls the copy constructor of CCombatAction_GenericStrikeResponseBase (0x006F83C0) under its real name now; before it had a made-up class for it. That was the open caller of C_IPTR_3, so this kit goes after it.

**Header.** engine/CCombatAction_StrikeResponseJackOfBladesIntoRush.h gets one switch, off by default: FABLE_RETAIL_VT_CCOMBATACTION_STRIKERESPONSEJACKOFBLADESINTORUSH, with the constructor and the other virtual functions of the class. Only the rows of the kit set it.

**CORRECTION, 2026-12-27, after the landing (a78e2a2f6f): the next paragraph is wrong.** The kit has no test file; the tests of 0x008C3A70, 0x008C3A80 and 0x008C3A90 are the old ones. "0 not passed" is their result. The new texts were written and not taken into the build; they come in C_TESTS_1.

**Tests.** The tests of 0x008C3A70, 0x008C3A80 and 0x008C3A90 call a virtual member function in place of the free function; they check the same value as before. The other three are not changed. All six pass.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse; better in 0x008C2530, 0x008C3C10.
- No used copy in the kit's objects differs from its home.

## 3. Open work

- Nothing.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 6.
- Behaviour tests (`logs/kit_tests.log`): 6 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 6 rows pass, 0 stop.
- Call targets (step 4c): C_JACKRUSH_1: 7 references, 0 BAD, 0 BAD VALUE, 0 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
- Row data (step 4d): C_JACKRUSH_1: 6 rows read, 0 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 6 row objects, 0 clashes; 5 new self names, 1 identical pick-any copies elsewhere, 0 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 0; NONAME lines 0.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_JACKRUSH_1 renamed homes 5 call sites 0 groups to look at 0
- Local classes (`local_models.py`): 6 sources, 0 new models, OK.
- Access letters against the PDBs (`access.py`): 92 names, 0 wrong.
- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): passed on this build (`logs/precheck.log`, last line).
- **Selection change (step 7d).** 1 homes, 0x008C3B10, go from strong to pick-any: 1 deleting destructor.
- Full gate, all steps, on this stage: GATES_PASS on ed603b23af (`logs/land_check.log`).

## Landing

- Queue subject: land: the class table of CCombatAction_StrikeResponseJackOfBladesIntoRush has its whole list of functions
- Body: The constructor and Clone of this strike response wrote a class table with one function in place of 81, and four functions of the table were landed as free functions with made-up names. All six rows use the shared class now. No function changes.
