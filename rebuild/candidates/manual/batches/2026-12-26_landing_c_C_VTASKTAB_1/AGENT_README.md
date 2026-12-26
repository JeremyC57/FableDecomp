# C_VTASKTAB_1: the village task classes stand on their shared headers and their tables have the names of the PDBs, 27 rows

Account C link-first kit, from A's list of wrong and short class tables. No function changes: every row's own bytes are Fable.exe's before and after.

## 1. What changes

27 rows. 10 functions take another name; the others keep theirs and only call by better names. Shared headers: 6 edited, 0 new; see below.

**Own names.** The names are shortened (no `class`, no allocator); the exact spellings are in logs/C_VTASKTAB_1.tsv.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x006582DF | `void * CVillageTaskBase_scalar_deleting_destructor(CVillageTaskBase *, int, unsigned int)` | `void * CVillageTaskBase::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0065ED8E | `bool CVillageTaskTorch_IsAnyCreatureAssignedToTask(CVillageTaskTorch *)` | `bool CVillageTaskTorch::IsAnyCreatureAssignedToTask(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0065EDAC | `bool CVillageTaskTorch_Methods::IsTaskAvailable(void)` | `bool CVillageTaskTorch::IsTaskAvailable(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0065EEF1 | `bool CVillageTaskPatrol_IsTaskAvailable(S *)` | `bool CVillageTaskPatrol::IsTaskAvailable(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0065EF86 | `bool CVillageTaskPickCrops_IsTaskAvailable(S *)` | `bool CVillageTaskPickCrops::IsTaskAvailable(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00860560 | `void CVillageTaskTorch::AssignCreatureToTask(CBaseObject *)` | `void CVillageTaskTorch::AssignCreatureToTask(CThing const &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00860750 | `void CVillageTaskHorn::AssignCreatureToTask(CBaseObject *)` | `void CVillageTaskHorn::AssignCreatureToTask(CThing const &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00860C00 | `void CVillageTaskPickCrops::AssignCreatureToTask(CBaseObject *)` | `void CVillageTaskPickCrops::AssignCreatureToTask(CThing const &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00860E20 | `void CVillageTaskSecuritySweep::AssignCreatureToTask(CBaseObject *)` | `void CVillageTaskSecuritySweep::AssignCreatureToTask(CThing const &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00860FC0 | `bool CVillageTaskSecuritySweep_IsTaskAvailable(S *)` | `bool CVillageTaskSecuritySweep::IsTaskAvailable(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |

**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe (calls to the rows above not repeated):

| Target | Name | Rows |
|---|---|---|
| 0x0099A380 | `CBaseObject::CBaseObject(void)` | 0x0065EE66 |
| 0x0099A430 | `CBaseObject::~CBaseObject(void)` | 0x006582DF |
| 0x01237F1C | `const CIntelligentPointer<CThing const>::`vftable'` | 0x0065EE66, 0x00860560, 0x00860750, 0x00860C00, 0x00860E20 |
| 0x0125A830 | `const CVillageTaskBase::`vftable'` | 0x006582DF |

**Flags.** CompilerFlags of the catalog (CATALOG_EDITS.tsv): 0x0065DCE8 /O2 /Oy /W3 /Os -> /O2 /Oy /W3, 0x0065EDBA - -> /O2 /Oy /W3 /d2inlS10, 0x0065EDF0 - -> /O2 /Oy /W3 /d2inlS10, 0x0065EE0C - -> /O2 /Oy /W3 /d2inlS10.

**Not a plain rename.** The class tables of `CVillageTaskBase` (0x0125A830), `CVillageTaskSecuritySweep` (0x0125A868), `CVillageTaskTorch` (0x0125A8AC), `CVillageTaskHorn` (0x0125A8D8), `CVillageTaskPatrol` (0x0125A900), `CVillageTaskPickCrops` (0x0125A928) and `CVillageTaskCarryCrate` (0x0125A950) were too short in the objects of fifteen rows. Those rows had their own small copies of the classes. A call through a missing slot would read the bytes behind the table. The kit has 27 rows.

**Class tables, slots before and after.** The length was read in Fable.exe. "Wrong slots" are the ones whose function has no home under the name in the table, or another home than Fable.exe's.

| Table | Class | Slots in Fable.exe | Slots at HEAD | Wrong slots at HEAD | Slots now | Wrong slots now | Rows |
|---|---|---|---|---|---|---|---|
| 0x01237F1C | `CIntelligentPointer<const CThing>` | 1 | 1 | 0 | 1 | 0 | 22 rows |
| 0x0125A830 | `CVillageTaskBase` | 9 | 2, 9 | 0, 1 | 9 | 0 | 18 rows |
| 0x0125A868 | `CVillageTaskSecuritySweep` | 9 | 2, 9 | 0, 1 | 9 | 0 | 0x0065DCE8 0x0065DD4A |
| 0x0125A8AC | `CVillageTaskTorch` | 10 | 1, 2 | 0 | 10 | 0 | 0x0065ED08 0x0065ED3D 0x0065ED59 |
| 0x0125A8D8 | `CVillageTaskHorn` | 9 | 1, 2, 9 | 0, 1 | 9 | 0 | 0x0065BE6C 0x0065EDBA 0x0065EDF0 0x0065EE0C |
| 0x0125A900 | `CVillageTaskPatrol` | 9 | 1, 2 | 0, 1 | 9 | 0 | 0x0065EE66 0x0065EEA0 0x0065EEBC |
| 0x0125A928 | `CVillageTaskPickCrops` | 9 | 1, 2 | 0 | 9 | 0 | 0x0065EEFF 0x0065EF35 0x0065EF51 |
| 0x0125A950 | `CVillageTaskCarryCrate` | 9 | 1, 2 | 0 | 9 | 0 | 0x006582DF 0x0065EFD8 0x0065EFF4 |

**Renamed homes.** 10 homes change their name. All new names are in the PDBs.

| Row | Name before | Name now |
|---|---|---|
| 0x006582DF | `?CVillageTaskBase_scalar_deleting_destructor@@YIPAXPAVCVillageTaskBase@@HI@Z` | `??_GCVillageTaskBase@@UAEPAXI@Z` |
| 0x0065EDAC | `?IsTaskAvailable@CVillageTaskTorch_Methods@@QAE_NXZ` | `?IsTaskAvailable@CVillageTaskTorch@@UBE_NXZ` |
| 0x0065EEF1 | `?CVillageTaskPatrol_IsTaskAvailable@@YI_NPAUS@@@Z` | `?IsTaskAvailable@CVillageTaskPatrol@@UBE_NXZ` |
| 0x0065EF86 | `?CVillageTaskPickCrops_IsTaskAvailable@@YI_NPAUS@@@Z` | `?IsTaskAvailable@CVillageTaskPickCrops@@UBE_NXZ` |
| 0x00860560 | `?AssignCreatureToTask@CVillageTaskTorch@@QAEXPAVCBaseObject@@@Z` | `?AssignCreatureToTask@CVillageTaskTorch@@UAEXABVCThing@@@Z` |
| 0x00860750 | `?AssignCreatureToTask@CVillageTaskHorn@@QAEXPAVCBaseObject@@@Z` | `?AssignCreatureToTask@CVillageTaskHorn@@UAEXABVCThing@@@Z` |
| 0x00860C00 | `?AssignCreatureToTask@CVillageTaskPickCrops@@QAEXPAVCBaseObject@@@Z` | `?AssignCreatureToTask@CVillageTaskPickCrops@@UAEXABVCThing@@@Z` |
| 0x00860E20 | `?AssignCreatureToTask@CVillageTaskSecuritySweep@@QAEXPAVCBaseObject@@@Z` | `?AssignCreatureToTask@CVillageTaskSecuritySweep@@UAEXABVCThing@@@Z` |
| 0x00860FC0 | `?CVillageTaskSecuritySweep_IsTaskAvailable@@YI_NPAUS@@@Z` | `?IsTaskAvailable@CVillageTaskSecuritySweep@@UBE_NXZ` |
| 0x0065ED8E | `?CVillageTaskTorch_IsAnyCreatureAssignedToTask@@YI_NPAVCVillageTaskTorch@@@Z` | `?IsAnyCreatureAssignedToTask@CVillageTaskTorch@@UBE_NXZ` |

**Deleting destructors.** 1 home of slot 0 had a made-up name and a hand-written body. The compiler writes this function beside the class table, and the file of another row of the class, mostly the constructor's, emits it now byte for byte as in Fable.exe. So each of these rows is a thin row of that file, without code of its own: 0x006582DF. The gate does not ask a HOME_CHANGE line for a deleting destructor.

**Local classes replaced by shared headers.** These rows wrote their own copies of classes that have a shared header, or that more than one row needs.

| Row | Local classes at HEAD that are gone | Local classes that stay |
|---|---|---|
| 0x006582DF | CVillageTaskBase | none |
| 0x0065DCE8 | CVillageTaskBase CVillageTaskSecuritySweep | none |
| 0x0065DD4A | CVillageTaskBase CVillageTaskSecuritySweep | none |
| 0x0065ED08 | CBaseIntelligentPointer CIntelligentPointer CVillageTask CVillageTaskTorch | none |
| 0x0065ED3D | CVillageTaskTorch | none |
| 0x0065ED59 | CVillageTaskBase CVillageTaskTorch | none |
| 0x0065EDAC | CVillageTaskTorch_Methods | none |
| 0x0065EDBA | CBaseIntelligentPointer CIntelligentPointer CVillageTask CVillageTaskHorn | none |
| 0x0065EDF0 | CVillageTaskHorn | none |
| 0x0065EE0C | CVillageTaskBase CVillageTaskHorn | none |
| 0x0065EE66 | CIntelligentPointerConstThing CVillageTask CVillageTaskPatrol | none |
| 0x0065EEA0 | CVillageTaskPatrol | none |
| 0x0065EEBC | CVillageTaskBase CVillageTaskPatrol | none |
| 0x0065EEF1 | S | none |
| 0x0065EEFF | CBaseIntelligentPointer CIntelligentPointer CVillageTask CVillageTaskPickCrops | none |
| 0x0065EF35 | CVillageTaskPickCrops | none |
| 0x0065EF51 | CVillageTaskBase CVillageTaskPickCrops | none |
| 0x0065EF86 | S | none |
| 0x0065EFD8 | CVillageTaskCarryCrate | none |
| 0x0065EFF4 | CVillageTaskBase CVillageTaskCarryCrate | none |
| 0x00860560 | CBaseIntelligentPointer CIntelligentPointer CVillageTaskTorch | none |
| 0x00860750 | CBaseIntelligentPointer CIntelligentPointer CVillageTaskHorn | none |
| 0x00860C00 | CBaseIntelligentPointer CIntelligentPointer CVillageTaskPickCrops | none |
| 0x00860E20 | CBaseIntelligentPointer CIntelligentPointer CVillageTaskSecuritySweep | none |
| 0x00860FC0 | S | none |

**Edited headers and new switches** (off by default, no change for a row that does not set them):

| Header | Switch | What it does | Rows that set it |
|---|---|---|---|
| engine/CIsHornTaskWithThisHorn.h | FABLE_RETAIL_CISHORNTASKWITHTHISHORN_CALL_OUTOFLINE | declares `operator()` 0x0065F116 without its body | 0x0065BE6C |
| engine/CVillageTaskHorn.h | FABLE_RETAIL_CVILLAGETASK_IMPLICIT_DTORS | leaves out the declaration of the destructor, which both PDBs mark as compiler-generated | 0x0065BE6C 0x0065DCE8 0x0065ED08 0x0065EE66 0x0065EEFF |
| engine/CVillageTaskPatrol.h | FABLE_RETAIL_CVILLAGETASK_IMPLICIT_DTORS | leaves out the declaration of the destructor, which both PDBs mark as compiler-generated | 0x0065BE6C 0x0065DCE8 0x0065ED08 0x0065EE66 0x0065EEFF |
| engine/CVillageTaskPickCrops.h | FABLE_RETAIL_CVILLAGETASK_IMPLICIT_DTORS | leaves out the declaration of the destructor, which both PDBs mark as compiler-generated | 0x0065BE6C 0x0065DCE8 0x0065ED08 0x0065EE66 0x0065EEFF |
| engine/CVillageTaskSecuritySweep.h | FABLE_RETAIL_CVILLAGETASK_IMPLICIT_DTORS | leaves out the declaration of the destructor, which both PDBs mark as compiler-generated | 0x0065BE6C 0x0065DCE8 0x0065ED08 0x0065EE66 0x0065EEFF |
| engine/CVillageTaskTorch.h | FABLE_RETAIL_CVILLAGETASKTORCH_VIRTUAL_ISANY | `IsAnyCreatureAssignedToTask` as a virtual function, slot 9 of the table, as in the PDBs | 0x0065ED08 0x0065ED8E 0x0065EDAC 0x00860560 |
| engine/CVillageTaskTorch.h | FABLE_RETAIL_CVILLAGETASK_IMPLICIT_DTORS | leaves out the declaration of the destructor, which both PDBs mark as compiler-generated | 0x0065BE6C 0x0065DCE8 0x0065ED08 0x0065EE66 0x0065EEFF |

**The Horn task hangs on its user 0x0065BE6C `CTCVillage::UpdateHornTasks`.** The constructor 0x0065EDBA has its body in the class: in Ego_r.pdb and FableWin.pdb the functions written out in the source file of the task classes stand in village_tasks.obj, and the constructor, the small functions `GetTaskType`, `IsValid` and `IsTaskAvailable` and the destructors stand in tc_village.obj, the object of their user. In FableWin.pdb the constructor (81) stands directly behind `UpdateHornTasks` (80); in Ego_r.pdb it is function 169 and `UpdateHornTasks` 89. engine/CVillageTaskHorn.h has this body already (`FABLE_RETAIL_HORN_TASKS`). The object of 0x0065BE6C held a copy of the constructor that differed from the home, because the header came in as speed code and the rest of the file kept a frame pointer. The header is read as size code now. The deleting destructors of `CIntelligentPointer<CThing>` and `<const CThing>` are speed code, as their homes 0x004A9710 and 0x0048A4F0 (engine/CIntelligentPointer_SpeedDeletingDtor.h). The file ends as size code without a frame pointer, which the templates written there need (0x0065D5A0, 0x0065D89B, 0x00660539, 0x0065F96D, 0x0065FFCA). The constructor of `CIntelligentPointer<CThing>` from a pointer, 0x004A96F0, and `CIsHornTaskWithThisHorn::operator()`, 0x0065F116, are declared only, and the file calls them as Fable.exe does. At HEAD seven copies in this object differed from Fable.exe; none does now.

**Fifteen rows change from local classes to the shared headers (not a plain rename).** 0x0065ED08, 0x0065EE66 and 0x0065EEFF, the constructors of Torch, Patrol and PickCrops, use engine/CVillageTaskTorch.h, engine/CVillageTaskPatrol.h and engine/CVillageTaskPickCrops.h. The destructors 0x0065ED59, 0x0065EEBC, 0x0065EF51 and 0x0065EFF4 and the deleting destructors 0x0065ED3D, 0x0065EEA0, 0x0065EF35, 0x0065EFD8 and 0x0065DD4A are thin rows of the constructor of their class. 0x0065EFD8 and 0x0065EFF4 of `CVillageTaskCarryCrate` hang on 0x0065EF94, whose file does not change.

**0x0065DCE8, the constructor of `CVillageTaskSecuritySweep`,** had its own copies of the class and its bases and defined a made-up class through a `#define` around the header. It uses engine/CVillageTaskSecuritySweep.h now, and its object also holds 0x0065DD4A.

**The destructors of the six classes are not declared.** Ego_r.pdb and FableWin.pdb mark them as compiler-generated, and Fable.exe shows it: none of the six stores its own class table. Only `~CVillageTaskBase` is written, with an empty body in the class; its table 0x0125A830 is stored in each of them.

**0x006582DF is `??_GCVillageTaskBase@@UAEPAXI@Z`.** Its row was a free function on a one-member class. It is a thin row of 0x0065EF94 now, whose object writes the table 0x0125A830.

**0x0065ED8E `IsAnyCreatureAssignedToTask` is slot 9 of the Torch table.** engine/CVillageTaskTorch.h declared it as an ordinary member. The three PDBs have `?IsAnyCreatureAssignedToTask@CVillageTaskTorch@@UBE_NXZ`, a virtual one, and the table 0x0125A8AC has it in a tenth slot; the tables of the other task classes end after nine. The header has the virtual declaration behind a switch.

**Eight functions in the tables take their names.** `IsTaskAvailable` of Torch, Patrol, PickCrops and SecuritySweep (0x0065EDAC, 0x0065EEF1, 0x0065EF86, 0x00860FC0) and `AssignCreatureToTask` of Torch, Horn, PickCrops and SecuritySweep (0x00860560, 0x00860750, 0x00860C00, 0x00860E20) were free functions, members of a made-up class or members with a `CBaseObject*`. Both PDBs have them as public virtual members, `bool IsTaskAvailable() const` and `void AssignCreatureToTask(const CThing&)`. Nothing calls them directly; they are reached through the tables. The rows of the other two classes, 0x0065EE50 and 0x00860FD0, have this form already.

**0x0065BE6C and the horn-task predicate.** The row also sets the switch `FABLE_RETAIL_CISHORNTASKWITHTHISHORN_CTOR_OUTOFLINE`, which the header has at HEAD. Fable.exe calls the constructor 0x0065F0FA at 0x0065BF03. Without the switch the object, and those of its thin rows, had a pick-any copy beside the strong home.

**Pointer tables that five rows no longer write.** Five destructors stop writing three pointer tables that they never use; the landed rows 0x005EDC00, 0x007BA1D0 and 0x0065E0F8 write these tables whole. The destructors 0x0065ED59, 0x0065EE0C, 0x0065EEBC, 0x0065EF51 and 0x0065EFF4 had local classes, and the constructor of the class was expanded in their files, so their objects wrote the table of the first pointer member. They include the file of the real constructor now. That constructor calls the pointer's constructor, as Fable.exe does, so the table is not in these objects any more; none of the five functions uses it. Landed rows outside the kit write the three tables whole (VT_GONE.tsv): 0x005EDC00 `CIntelligentPointer<CThing>`, 0x007BA1D0 `CIntelligentPointer<CThingObject>`, 0x0065E0F8 `CIntelligentPointer<const CThingTrackNode>`. In the objects of the constructors 0x004A96F0 and 0x0065E133 slot 0 of the first two tables still has a made-up name (homes 0x004A9710 and 0x0065D7BA); that is open work.

**Tests.** No test changes. Every row's test was run with the new text and passes.

**Comments.** The rows that change have new head comments; notes on the local class copies are gone.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse; better in 0x0065BE6C, 0x0065DCE8, 0x0065DD4A, 0x0065ED08, 0x0065ED3D, 0x0065ED59, 0x0065EDBA, 0x0065EDF0, 0x0065EE0C, 0x0065EE66, 0x0065EEA0, 0x0065EEBC, 0x0065EEFF, 0x0065EF35, 0x0065EF51, 0x0065EFD8, 0x0065EFF4, 0x00860560, 0x00860750, 0x00860C00, 0x00860E20.
- Slot names against the homes: all 349 slots of the 8 class tables in the objects of the kit were read; the function at each address of Fable.exe has the same name in the table and in its own row (0 others, 0 slots without a row).
- No used copy in the objects of the 27 compiled rows differs from its home, the landed rows that run with the kit included.

## 3. Open work

- Rows outside the kit that still call one of these functions by another name (target: rows): 0x0099A430: 21 rows; 0x01237F1C: 22 rows.
- The deleting destructors 0x004A9710 of `CIntelligentPointer<CThing>` and 0x0065D7BA of `CIntelligentPointer<CThingObject>` still have a made-up name in the tables of some landed rows outside the kit, among them the constructors 0x004A96F0 and 0x0065E133.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 27.
- Behaviour tests (`logs/kit_tests.log`): 27 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 27 rows pass, 0 stop.
- Call targets (step 4c): C_VTASKTAB_1: 105 references, 0 BAD, 0 BAD VALUE, 0 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
- Row data (step 4d): C_VTASKTAB_1: 27 rows read, 0 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 27 row objects, 0 clashes; 26 new self names, 15 identical pick-any copies elsewhere, 0 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 0; NONAME lines 0.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_VTASKTAB_1 renamed homes 26 call sites 10, groups to look at 1: 0x0065C781 calls 0x0065BE6C and has no census entry. Its HEAD text was compiled and calls it by the name that the kit has
- Local classes (`local_models.py`): 27 sources, 0 new models, OK.
- Access letters against the PDBs (`access.py`): 141 names, 0 wrong.
- Header text (`hdreq.py`): 6 edited headers, 69 including rows; the text after the preprocessor changes in 0 rows outside the kit.
- The rows built are the rows claimed: 27.
- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): passed on this build (`logs/precheck.log`, last line).
- **Selection change (step 7d).** 2 homes, 0x006582DF, 0x0065EDBA, go from strong to pick-any: 1 deleting destructor, 1 with the reason in HOME_CHANGE.tsv (0x0065EDBA).
- Full gate, all steps, on this stage: GATES_PASS on 51fde49450 (`logs/land_check.log`).

## Landing

- Queue subject: land: the village task classes stand on their shared headers and their class tables have the names of the PDBs, 27 rows
- Body: Six village task classes and their base had local class models in the files of the constructors, destructors and deleting destructors, so the class tables in those objects had one or two slots instead of nine or ten. The files use the shared headers now and every slot has the name of the PDBs.
