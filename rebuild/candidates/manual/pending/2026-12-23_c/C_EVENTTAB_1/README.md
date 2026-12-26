# C_EVENTTAB_1: the action events write their whole class tables, 40 rows

Account C link-first kit, from A's list of wrong and short class tables. No function changes: every row's own bytes are Fable.exe's before and after.

## 1. What changes

40 rows. 11 functions take another name; the others keep theirs and only call by better names. Shared headers: 2 edited, 0 new; see below.

**Own names.** The names are shortened (no `class`, no allocator); the exact spellings are in logs/C_EVENTTAB_1.tsv.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x006953C0 | `void * CActionEventBase::ScalarDeletingDestructor(unsigned int)` | `void * NCreatureAction::CActionEventBase::`scalar deleting dtor'(unsigned int)` | FableWin.pdb, Ego_d.pdb |
| 0x00695450 | `void * CActionEventTriggerParticle_CompositeScalarDeletingDestructor(void *, int, unsig...` | `void * NCreatureAction::CActionEventTriggerParticle::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x006954D0 | `void * CActionEventCameraShake::ScalarDeletingDestructor(unsigned int)` | `void * NCreatureAction::CActionEventCameraShake::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00695540 | `void * CActionEventSound::ScalarDeletingDestructor(unsigned int)` | `void * NCreatureAction::CActionEventSound::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x006955B0 | `void * CActionEventShot::ScalarDeletingDestructor(unsigned int)` | `void * NCreatureAction::CActionEventShot::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00695640 | `void * CActionEventExplosion_CompositeScalarDeletingDestructor(void *, int, unsigned int)` | `void * NCreatureAction::CActionEventExplosion::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x006956E0 | `void * CActionEventAddObject_CompositeScalarDeletingDestructor(void *, int, unsigned int)` | `void * NCreatureAction::CActionEventAddObject::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00695760 | `void * CActionEventRemoveObject_CompositeScalarDeletingDestructor(void *, int, unsigned...` | `void * NCreatureAction::CActionEventRemoveObject::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00870D70 | `bool CActionEventAddObject::SetDataFromString(CCharString const &)` | `bool NCreatureAction::CActionEventAddObject::SetDataFromString(CCharString const &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00871250 | `void CActionEventCameraShake::Dispatch(CActionEventContext const &)` | `void NCreatureAction::CActionEventCameraShake::Dispatch(CCreatureActionBase &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008718B0 | `void CActionEventAddObject::Dispatch(CCreatureActionBase const &)` | `void NCreatureAction::CActionEventAddObject::Dispatch(CCreatureActionBase &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |

**Flags.** CompilerFlags of the catalog (CATALOG_EDITS.tsv): 0x006920F0 - -> /O2 /Oy /W3 /Gr, 0x00692120 - -> /O2 /Oy /W3 /Gr, 0x00692150 - -> /O2 /Oy /W3 /Gr, 0x00692170 - -> /O2 /Oy /W3 /Gr, 0x00692190 - -> /O2 /Oy /W3 /Gr, 0x006921B0 - -> /O2 /Oy /W3 /Gr, 0x006921D0 - -> /O2 /Oy /W3 /Gr, 0x006921F0 - -> /O2 /Oy /W3 /Gr, 0x00692210 - -> /O2 /Oy /W3 /Gr, 0x00692230 - -> /O2 /Oy /W3 /Gr, 0x00692250 - -> /O2 /Oy /W3 /Gr, 0x00692270 - -> /O2 /Oy /W3 /Gr, 0x006922A0 - -> /O2 /Oy /W3 /Gr, 0x006922C0 - -> /O2 /Oy /W3 /Gr, 0x006922E0 - -> /O2 /Oy /W3 /Gr, 0x006953C0 - -> /O2 /Oy /W3 /Gr, 0x006953E0 - -> /O2 /Oy /W3 /Gr, 0x00695400 - -> /O2 /Oy /W3 /Gr, 0x00695450 - -> /O2 /Oy /W3 /Gr, 0x00695480 - -> /O2 /Oy /W3 /Gr, 0x006954D0 - -> /O2 /Oy /W3 /Gr, 0x006954F0 - -> /O2 /Oy /W3 /Gr, 0x00695540 - -> /O2 /Oy /W3 /Gr, 0x00695560 - -> /O2 /Oy /W3 /Gr, 0x006955B0 - -> /O2 /Oy /W3 /Gr, 0x006955D0 - -> /O2 /Oy /W3 /Gr, 0x006955F0 - -> /O2 /Oy /W3 /Gr, 0x00695640 - -> /O2 /Oy /W3 /Gr, 0x00695670 - -> /O2 /Oy /W3 /Gr, 0x00695690 - -> /O2 /Oy /W3 /Gr, 0x006956E0 - -> /O2 /Oy /W3 /Gr, 0x00695710 - -> /O2 /Oy /W3 /Gr, 0x00695760 - -> /O2 /Oy /W3 /Gr.

**Not a plain rename.** The rows of the action events had local copies of `CActionEventBase` and its seven derived classes, most of them outside the namespace `NCreatureAction`, and wrote class tables with fewer slots than Fable.exe has. The eight deleting destructors and three other functions had names or parameter types that are in no PDB. A call through a missing slot would read the bytes behind the table. The kit has 40 rows.

**Class tables, slots before and after.** The length was read in Fable.exe. "Wrong slots" are the ones whose function has no home under the name in the table, or another home than Fable.exe's.

| Table | Class | Slots in Fable.exe | Slots at HEAD | Wrong slots at HEAD | Slots now | Wrong slots now | Rows |
|---|---|---|---|---|---|---|---|
| 0x0125C0C0 | `NCreatureAction::CActionEventBase` | 5 | 1, 5 | 0 | 5 | 0 | 34 rows |
| 0x0125C0D8 | `NCreatureAction::CActionEventTriggerParticle` | 5 | 2, 5 | 0, 1, 2 | 5 | 0 | 34 rows |
| 0x0125C0FC | `NCreatureAction::CActionEventCameraShake` | 5 | 1, 4, 5 | 0, 2 | 5 | 0 | 34 rows |
| 0x0125C11C | `NCreatureAction::CActionEventSound` | 5 | 1, 4, 5 | 0, 2 | 5 | 0 | 34 rows |
| 0x0125C13C | `NCreatureAction::CActionEventShot` | 5 | 1, 4, 5 | 0, 2 | 5 | 0 | 34 rows |
| 0x0125C154 | `NCreatureAction::CActionEventExplosion` | 5 | 1, 2, 5 | 0, 2 | 5 | 0 | 34 rows |
| 0x0125C178 | `NCreatureAction::CActionEventAddObject` | 5 | 2, 5 | 0, 1, 2 | 5 | 0 | 34 rows |
| 0x0125C1A0 | `NCreatureAction::CActionEventRemoveObject` | 5 | 1, 4, 5 | 0, 2 | 5 | 0 | 34 rows |

**Renamed homes.** 11 homes change their name. All new names are in the PDBs.

| Row | Name before | Name now |
|---|---|---|
| 0x006953C0 | `?ScalarDeletingDestructor@CActionEventBase@@QAEPAXI@Z` | `??_GCActionEventBase@NCreatureAction@@UAEPAXI@Z` |
| 0x00695450 | `?CActionEventTriggerParticle_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCActionEventTriggerParticle@NCreatureAction@@UAEPAXI@Z` |
| 0x006954D0 | `?ScalarDeletingDestructor@CActionEventCameraShake@@QAEPAXI@Z` | `??_GCActionEventCameraShake@NCreatureAction@@UAEPAXI@Z` |
| 0x00695540 | `?ScalarDeletingDestructor@CActionEventSound@@QAEPAXI@Z` | `??_GCActionEventSound@NCreatureAction@@UAEPAXI@Z` |
| 0x006955B0 | `?ScalarDeletingDestructor@CActionEventShot@@QAEPAXI@Z` | `??_GCActionEventShot@NCreatureAction@@UAEPAXI@Z` |
| 0x00695640 | `?CActionEventExplosion_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCActionEventExplosion@NCreatureAction@@UAEPAXI@Z` |
| 0x006956E0 | `?CActionEventAddObject_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCActionEventAddObject@NCreatureAction@@UAEPAXI@Z` |
| 0x00695760 | `?CActionEventRemoveObject_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCActionEventRemoveObject@NCreatureAction@@UAEPAXI@Z` |
| 0x00870D70 | `?SetDataFromString@CActionEventAddObject@@QAE_NABVCCharString@@@Z` | `?SetDataFromString@CActionEventAddObject@NCreatureAction@@MAE_NABVCCharString@@@Z` |
| 0x00871250 | `?Dispatch@CActionEventCameraShake@@QAEXABUCActionEventContext@@@Z` | `?Dispatch@CActionEventCameraShake@NCreatureAction@@UAEXAAVCCreatureActionBase@@@Z` |
| 0x008718B0 | `?Dispatch@CActionEventAddObject@@UAEXABVCCreatureActionBase@@@Z` | `?Dispatch@CActionEventAddObject@NCreatureAction@@UAEXAAVCCreatureActionBase@@@Z` |

**Deleting destructors.** 8 homes of slot 0 had a made-up name and a hand-written body. The compiler writes this function beside the class table, and the file of another row of the class, mostly the constructor's, emits it now byte for byte as in Fable.exe. So each of these rows is a thin row of that file, without code of its own: 0x006953C0 0x00695450 0x006954D0 0x00695540 0x006955B0 0x00695640 0x006956E0 0x00695760. The gate does not ask a HOME_CHANGE line for a deleting destructor.

**Local classes replaced by shared headers.** These rows wrote their own copies of classes that have a shared header, or that more than one row needs.

| Row | Local classes at HEAD that are gone | Local classes that stay |
|---|---|---|
| 0x006920F0 | CActionEventBase | none |
| 0x00692120 | CActionEventBase_00692120 CActionEventTriggerParticle CCharString | none |
| 0x00692150 | CActionEventTriggerParticle CCharString | none |
| 0x00692170 | CActionEventBase CActionEventCameraShake | none |
| 0x00692190 | CActionEventCameraShake CCharString | none |
| 0x006921B0 | CActionEventBase CActionEventSound | none |
| 0x006921D0 | CActionEventSound CCharString | none |
| 0x006921F0 | CActionEventBase CActionEventShot | none |
| 0x00692210 | CActionEventShot CCharString | none |
| 0x00692230 | CActionEventBase CActionEventExplosion | none |
| 0x00692250 | CActionEventExplosion CCharString | none |
| 0x00692270 | CActionEventAddObject CActionEventBase_00692270 CCharString | none |
| 0x006922A0 | CActionEventAddObject CCharString | none |
| 0x006922C0 | CActionEventBase CActionEventRemoveObject | none |
| 0x006953C0 | CActionEventBase | none |
| 0x006953E0 | CActionEventBase CActionEventTriggerParticle | none |
| 0x00695400 | CActionEventBase CActionEventTriggerParticle | none |
| 0x00695450 | CCharString CObject_00695450 | none |
| 0x00695480 | CActionEventBase CActionEventCameraShake | none |
| 0x006954D0 | CActionEventCameraShake | none |
| 0x006954F0 | CActionEventBase CActionEventSound | none |
| 0x00695540 | CActionEventSound | none |
| 0x00695560 | CActionEventBase CActionEventShot | none |
| 0x006955B0 | CActionEventShot | none |
| 0x006955D0 | CActionEventBase CActionEventExplosion | none |
| 0x006955F0 | CActionEventBase CActionEventExplosion CCharString | none |
| 0x00695640 | CCharString | none |
| 0x00695670 | CActionEventAddObject CActionEventBase | none |
| 0x00695690 | CActionEventAddObject CActionEventBase | none |
| 0x006956E0 | CCharString CObject_006956e0 | none |
| 0x00695710 | CActionEventBase CActionEventRemoveObject | none |
| 0x00695760 | CCharString | none |
| 0x00870C50 | CActionEventSound CCharString | none |
| 0x00870D70 | CActionEventAddObject CCharString | none |
| 0x00870DE0 | CActionEventRemoveObject | none |
| 0x00871250 | CActionEventCameraShake CActionEventContext CBaseIntelligentPointer CIntelligentPointer CTCDRumble | none |
| 0x008718B0 | CActionEventAddObject CDefinitionManager CGameDefinitionManager CMainGameComponent CRightHandedSet CTCCarrying CThingObject | none |
| 0x00871A10 | CActionEventRemoveObject CDefinitionManager CGameDefinitionManager CTCCarrying | none |

**Edited headers and new switches** (off by default, no change for a row that does not set them):

| Header | Switch | What it does | Rows that set it |
|---|---|---|---|
| engine/CCreatureActionBase.h | FABLE_RETAIL_CCREATUREACTIONBASE_GETPCREATURE | the inline function `GetPCreature` | 0x00871250 |
| engine/NCreatureActionEvents.h | FABLE_RETAIL_ACTION_EVENTS_CLASS_BODIES | the constructors, `GetHook` and `Alloc` with their bodies in the classes | 0x006932B0 |

**Compiler flags in the catalog.** The 33 thin rows of 0x006932B0 take the flags of that file, `/O2 /Oy /W3 /Gr`; they had the default without `/Gr` (`CATALOG_EDITS.tsv`).

**One source file.** `RegisterActionEventTypes` (0x006932B0) creates one object of each class. With engine/NCreatureActionEvents.h its object gives the constructors, `GetHook`, `Alloc` and the deleting destructors byte for byte and with the relocations of Fable.exe, so 33 rows are thin rows of it. They lose their local classes (not a plain rename).

**Why these bodies stand in the header.** The classes have a source file of their own: all seven `Dispatch` and all seven `SetDataFromString` stand in creature_action_events.obj in both PDBs (Fable.exe 0x00870C40 to 0x00871A80). `GetHook` and `Alloc` stand in creature_action_base.obj in both PDBs, and the constructors stand there in FableWin.pdb, the only one of the two with a record for them. The order is the second sign: in Fable.exe they are among the functions made on demand, 0x006920F0 to 0x006922E0, not beside the functions of the classes' own file.

**`Dispatch` takes a `CCreatureActionBase&`.** 0x00871250 and 0x008718B0 had other parameter types; both PDBs have `UAEXAAVCCreatureActionBase@@@Z`. 0x00871250 reads the creature with `GetPCreature`, which both PDBs have.

**`SetDataFromString` is protected and virtual** in the PDBs (`MAE`); 0x00870D70 takes that name.

**Tests.** The tests of 0x00692210 and 0x006922A0 change. The object of the row now names whole class tables, so each test has stand-ins for the virtual functions that it does not call. They check the same as before.

**Comments.** The 33 thin rows have new head comments; the comment of 0x00870C50 names the parameter type of slot 1 as the PDBs do. Four landed comments gave a wrong length: 0x00692120 and 0x00692270 have 38 bytes in Fable.exe (48 was stated), 0x00695400 and 0x00695690 have 65 (63 was stated).

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse; better in 0x006920F0, 0x00692120, 0x00692170, 0x006921B0, 0x006921F0, 0x00692230, 0x00692270, 0x006922C0, 0x006932B0, 0x00695400, 0x00695480, 0x006954F0, 0x00695560, 0x006955F0, 0x00695690, 0x00695710.
- Slot names against the homes: all 1360 slots of the 8 class tables in the objects of the kit were read; the function at each address of Fable.exe has the same name in the table and in its own row (0 others, 0 slots without a row).
- No used copy in the objects of the 40 compiled rows differs from its home, the landed rows that run with the kit included.

## 3. Open work

none

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 40.
- Behaviour tests (`logs/kit_tests.log`): 40 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 40 rows pass, 0 stop.
- Call targets (step 4c): C_EVENTTAB_1: 229 references, 0 BAD, 0 BAD VALUE, 0 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
- Row data (step 4d): C_EVENTTAB_1: 40 rows read, 9 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 40 row objects, 0 clashes; 38 new self names, 0 identical pick-any copies elsewhere, 0 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 0; NONAME lines 0.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_EVENTTAB_1 renamed homes 23 call sites 1 groups to look at 1. The group is `RegisterActionEventTypes` (0x006932B0, called in 0x006F5C10 at 0x006F5C1C); it keeps its name
- Local classes (`local_models.py`): 40 sources, 0 new models, OK.
- Access letters against the PDBs (`access.py`): 133 names, 0 wrong.
- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): passed on this build (`logs/precheck.log`, last line).
- **Selection change (step 7d).** 33 homes, 0x006920F0, 0x00692120, 0x00692150, 0x00692170, 0x00692190, 0x006921B0, 0x006921D0, 0x006921F0, 0x00692210, 0x00692230, 0x00692250, 0x00692270, 0x006922A0, 0x006922C0, 0x006922E0, 0x006953C0, 0x006953E0, 0x00695400, 0x00695450, 0x00695480, 0x006954D0, 0x006954F0, 0x00695540, 0x00695560, 0x006955B0, 0x006955D0, 0x006955F0, 0x00695640, 0x00695670, 0x00695690, 0x006956E0, 0x00695710, 0x00695760, go from strong to pick-any: 8 deleting destructors, 25 with the reason in HOME_CHANGE.tsv (0x006920F0, 0x00692120, 0x00692150, 0x00692170, 0x00692190, 0x006921B0, 0x006921D0, 0x006921F0, 0x00692210, 0x00692230, 0x00692250, 0x00692270, 0x006922A0, 0x006922C0, 0x006922E0, 0x006953E0, 0x00695400, 0x00695480, 0x006954F0, 0x00695560, 0x006955D0, 0x006955F0, 0x00695670, 0x00695690, 0x00695710).
- Full gate, all steps, on this stage: GATES_PASS on cad100a615 (`logs/land_check.log`).

## Landing

- Queue subject: land: the action events of creatures write their whole class tables, 40 rows
- Body: CCreatureActionBase::RegisterActionEventTypes makes one object of each of the seven action event classes. The rows of the constructors, GetHook, Alloc and deleting destructors come from its source file, and the eight class tables have the slots and the length of Fable.exe.
