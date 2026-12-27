# C_IPTR_3: Rows that wrote their own CIntelligentPointer take the shared one, third part: the last wrong class tables, with CCombatAction_GenericStrikeResponseBase and CCombatAction_GenericStrikeResponse

Account C link-first kit, from A's list of wrong class tables (group IPTR). No function changes: every row's own bytes are Fable.exe's before and after.

## 1. What changes

23 rows. 4 functions take another name; the others keep theirs and only call by better names. No shared header is edited.

**Own names.** The names are shortened (no `class`, no allocator); the exact spellings are in logs/C_IPTR_3.tsv.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x006F84A0 | `void * CCombatAction_GenericStrikeResponseBase_CompositeScalarDeletingDestructor(void *...` | `void * CCombatAction_GenericStrikeResponseBase::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00868330 | `void * CCombatAction_GenericStrikeResponse_scalar_deleting_destructor(CCombatAction_Gen...` | `void * CCombatAction_GenericStrikeResponse::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00868500 | `CCombatAction_GenericStrikeResponseBase * CCombatAction_GenericStrikeResponse::Clone(void)` | `CCreatureActionBase * CCombatAction_GenericStrikeResponse::Clone(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0097FBE0 | `EAIActionReturn CAIStateGroupBase::AIAction_RunAwayFrom(CIntelligentPointerConstThing, ...` | `EAIActionReturn CAIStateGroupBase::AIAction_RunAwayFrom(CIntelligentPointer<CThing const>, CCreatureActionBase const &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |

**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe (calls to the rows above not repeated):

| Target | Name | Rows |
|---|---|---|
| 0x004AD520 | `void std::vector<CIntelligentPointer<CThing>>::push_back(CIntelligentPointer<CThing> const &)` | 0x007CC2B0, 0x007F8890, 0x0080CA20 |
| 0x004BDE90 | `long NGraphicAppearance::CTCGraphicAppearance::GetNoHelperPoints(CCharString const &, float) const` | 0x007F8890 |
| 0x004BE000 | `long NGraphicAppearance::CTCGraphicAppearance::GetNoDummyObjects(CCharString const &, float) const` | 0x007F8890 |
| 0x01237F1C | `const CIntelligentPointer<CThing const>::`vftable'` | 0x008678B0 |
| 0x01238C6C | `const CIntelligentPointer<CThing>::`vftable'` | 0x00883A30, 0x008840B0 |
| 0x0125AAEC | `const CIntelligentPointer<CThingCreatureBase const>::`vftable'` | 0x0097FBE0 |

**Not a plain rename.** Fifteen rows wrote a pointer class of their own in place of CIntelligentPointer<T>. So their objects held its class table with a function too many (a made-up one before or in place of the deleting destructor, which is the only one in Fable.exe), or under another name. They take engine/CIntelligentPointer.h now; where the row's own CThing model stays, it gets its real base class CBaseObject (engine/CBaseObject.h, two virtual functions and the pointer at +0x04), which the shared pointer class needs, and the padding begins after it. The other six rows are the constructors of CCombatAction_GenericStrikeResponseBase, the constructor and the Clone function of CCombatAction_GenericStrikeResponse, and CCombatActionBase::SetTarget; they take the shared headers of these classes. Two more rows, 0x006F84A0 and 0x00868330, are slot 0 of the two action tables. They were landed as free functions under made-up names; the compiler writes them with the tables, so they are thin rows of 0x006F83C0 and 0x00867990 now, with the same bytes.

**Tables, before and after.** 8 tables, each read in Fable.exe up to the next word that is no code address.

| Table | Class | Slots in Fable.exe | Rows whose object has it right now and had not at HEAD | Name or state at HEAD |
|---|---|---|---|---|
| 0x01237F1C | `?$CIntelligentPointer@$$CBVCThing@@` | 1 | 0x005EA9B0 0x0076CC00 0x008678B0 | wrong or short, `CIntelligentPointer_CThingConst` |
| 0x01238C6C | `?$CIntelligentPointer@VCThing@@` | 1 | 0x006CA4E0 0x006D5180 0x0078C4C0 0x007CC2B0 0x007DF130 0x007F8890 0x0080CA20 0x0085AA90 0x00883A30 0x008840B0 0x008F5490 | wrong or short, `CIntelligentPointer_01238c6c` |
| 0x0123E7E0 | `?$CIntelligentPointer@VCThingAICreature@@` | 1 | 0x006D5180 0x00730070 | wrong or short |
| 0x01244344 | `?$CIntelligentPointer@VCThingBuilding@@` | 1 | 0x00730070 | wrong or short |
| 0x0125AAEC | `?$CIntelligentPointer@$$CBVCThingCreatureBase@@` | 1 | 0x0097FBE0 | `CIntelligentPointerConstCreature` |
| 0x0125B1B8 | `?$CIntelligentPointer@VCThingSoundEmitter@@` | 1 | 0x0066AEF0 | wrong or short |
| 0x01264734 | `CCombatAction_GenericStrikeResponseBase` | 81 | 0x006F83C0 0x008678B0 0x00867950 | wrong or short |
| 0x012771FC | `CCombatAction_GenericStrikeResponse` | 81 | 0x00867990 0x00868500 | wrong or short |

**Local classes replaced by the shared headers.**

| Row | Local classes at HEAD that are gone |
|---|---|
| 0x005EA9B0 | CBaseIntelligentPointer CIntelligentPointer |
| 0x0066AEF0 | CBaseIntelligentPointer CIntelligentPointer CThingSoundEmitter |
| 0x006CA4E0 | CBaseIntelligentPointer CIntelligentPointer |
| 0x006D5180 | CBaseIntelligentPointer CIntelligentPointer |
| 0x006F83C0 | CBaseIntelligentPointer CCombatActionBase CCombatAction_GenericStrikeResponseBase CIntelligentPointer |
| 0x006F84A0 | CCombatActionBase |
| 0x00730070 | CBaseIntelligentPointer CIntelligentPointer |
| 0x0076CC00 | CBaseIntelligentPointer CIntelligentPointer |
| 0x0078C4C0 | CBaseIntelligentPointer CIntelligentPointer CThing |
| 0x007CC2B0 | CBaseIntelligentPointer CIntelligentPointer CRetailVector |
| 0x007DF130 | CBaseIntelligentPointer CIntelligentPointer |
| 0x007F8890 | CBaseIntelligentPointer CIntelligentPointer CParticleList |
| 0x0080CA20 | CBaseIntelligentPointer CIntelligentPointer CRetailVector |
| 0x0085AA90 | CBaseIntelligentPointer CCombatActionBase CIntelligentPointer |
| 0x008678B0 | CCombatActionBase CCombatAction_GenericStrikeResponseBase CIntelligentPointer_CThingConst CSoundPair |
| 0x00867950 | CCombatActionBase CCombatAction_GenericStrikeResponseBase |
| 0x00867990 | CCombatAction_GenericStrikeResponse CCombatAction_GenericStrikeResponseBase |
| 0x00868500 | CCombatAction_GenericStrikeResponse CCombatAction_GenericStrikeResponseBase |
| 0x008F5490 | CBaseIntelligentPointer CIntelligentPointer |
| 0x0097FBE0 | CIntelligentPointerConstCreature CIntelligentPointerConstThing |

**Names of the kit's own rows.** All new names are in the PDBs.

| Row | Name before | Name now |
|---|---|---|
| 0x00868500 | `?Clone@CCombatAction_GenericStrikeResponse@@QAEPAVCCombatAction_GenericStrikeResponseBase@@XZ` | `?Clone@CCombatAction_GenericStrikeResponse@@EBEPAVCCreatureActionBase@@XZ` |
| 0x0097FBE0 | `?AIAction_RunAwayFrom@CAIStateGroupBase@@QAE?AW4EAIActionReturn@@UCIntelligentPointerConstThing@@PAVCCreatureActionBase@@@Z` | `?AIAction_RunAwayFrom@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@V?$CIntelligentPointer@$$CBVCThing@@@@ABVCCreatureActionBase@@@Z` |
| 0x006F84A0 | `?CCombatAction_GenericStrikeResponseBase_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCCombatAction_GenericStrikeResponseBase@@UAEPAXI@Z` |
| 0x00868330 | `?CCombatAction_GenericStrikeResponse_scalar_deleting_destructor@@YIPAXPAVCCombatAction_GenericStrikeResponse@@HI@Z` | `??_GCCombatAction_GenericStrikeResponse@@UAEPAXI@Z` |

0x0097FBE0 is protected and takes the action by const reference in both PDBs; the parameter is not used, so no byte depends on it. The Clone function is private, const and virtual there, as in its neighbours. 0x007F8890 also calls CTCGraphicAppearance's two functions 0x004BE000 and 0x004BDE90 under their PDB names (in the namespace NGraphicAppearance, const), and 0x007CC2B0, 0x007F8890 and 0x0080CA20 call the real vector<CIntelligentPointer<CThing> >::push_back (0x004AD520). These three rows and their names come from CB3's unfinished draft C_LEFTOVER_2 (account C); 0x008678B0 was with ED1 before and was given to this kit.

**Three homes go from strong to pick-any.** 0x006F84A0 and 0x00868330 are the two deleting destructors: the compiler writes them with the class tables, so every object with the table has its own copy. The third is 0x006F83C0 (HOME_CHANGE.tsv, on A's list since 2026-12-25 16:04 UTC). It is the copy constructor of CCombatAction_GenericStrikeResponseBase. Both PDBs mark it as made by the compiler (attribute 0x103), and both have it in creature_action_register.obj, while the two constructors written by hand (0x008678B0, 0x00867950) are in combat_action_generic_response.obj. So the row writes it as the implicit copy constructor now; two unused functions in its file make the compiler write it out of line (`Fidelity: scaffolding, not retail`).

**No header changes.** engine/CCombatAction_GenericStrikeResponseBase.h and engine/CCombatAction_GenericStrikeResponse.h are used as they are, with switches they already have.

**Size-mode deleting destructor.** 0x006D5180 and 0x00730070 use CIntelligentPointer<CThingAICreature>, whose deleting destructor Fable.exe has as size-mode code (0x004D6931); they set the landed switch for it (FABLE_RETAIL_TRESPASSER_CREATURE_POINTER_OWNER_PASS32), so their copies equal the home.

**Tests.** No test changes. Every row's test was run with the new text and passes.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse; better in 0x005EA9B0, 0x0066AEF0, 0x006CA4E0, 0x006D5180, 0x006F83C0, 0x00730070, 0x0076CC00, 0x0078C4C0, 0x007CC2B0, 0x007DF130, 0x007F8890, 0x0080CA20, 0x0085AA90, 0x008678B0, 0x00867950, 0x00867990, 0x00868500, 0x00883A30, 0x008840B0, 0x008F5490, 0x0097FBE0.
- No used copy in the kit's objects differs from its home.

## 3. Open work

- Rows outside the kit that still call one of these functions by another name (target: rows): 0x004AD520: 0x0078839A, 0x007898A3, 0x0078F4D0, 0x007949F0, 0x007CDD10, 0x008F5060, 0x008F5220; 0x01237F1C: 39 rows; 0x01238C6C: 42 rows; 0x0125AAEC: 0x00669230, 0x007DDF90, 0x00835C20, 0x009826D0.
- The class table 0x012808EC of CCombatAction_StrikeResponseJackOfBladesIntoRush (0x008C2530, 0x008C3C10) stays short here: three of its functions (0x008C3A70, 0x008C3A80, 0x008C3A90) are landed as free functions with made-up names. 0x008C3C10 also calls the copy constructor 0x006F83C0 by the made-up name `??0CBase_006f83c0@@QAE@ABU0@@Z`, as at HEAD (OPEN_CALLERS.tsv). The class goes whole into C_JACKRUSH_1.
- 0x00883A30 and 0x008840B0 keep the made-up class name CIntelligentPointer_01238c6c: a class with a CIntelligentPointer<CThing> and a flag byte. Fable.exe has neither a call of the two nor a table of the class, so its name is not found yet.
- The rows of the same group whose tables are right (only the local class is not) are in C_IPTR_2.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 23.
- Behaviour tests (`logs/kit_tests.log`): 23 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 23 rows pass, 0 stop.
- Call targets (step 4c): C_IPTR_3: 326 references, 0 BAD, 0 BAD VALUE, 6 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
- Row data (step 4d): C_IPTR_3: 23 rows read, 18 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 23 row objects, 0 clashes; 9 new self names, 3 identical pick-any copies elsewhere, 0 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 0; NONAME lines 0.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_IPTR_3 renamed homes 8 call sites 6 groups to look at 1 (the call of 0x00867990 in 0x00667450: read by hand, the row has the same name for it as the home).
- Local classes (`local_models.py`): 23 sources, 0 new models, OK.
- Access letters against the PDBs (`access.py`): 331 names, 0 wrong.
- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): passed on this build (`logs/precheck.log`, last line).
- **Selection change (step 7d).** 3 homes, 0x006F83C0, 0x006F84A0, 0x00868330, go from strong to pick-any: 2 deleting destructors, 1 with the reason in HOME_CHANGE.tsv (0x006F83C0).
- Full gate, all steps, on this stage: GATES_PASS on 1fd621287e (`logs/land_check.log`).

## Landing

- Queue subject: land: 8 class tables of CIntelligentPointer and of the generic strike response actions, 23 rows
- Body: These rows had classes of their own, so their objects held short class tables. They take the shared CIntelligentPointer and the shared action classes now, and four functions get their real names. No function changes.
