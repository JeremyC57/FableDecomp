# C_SHAPETAB_1: the shape classes write their whole class tables, 12 rows

Account C link-first kit, from A's list of wrong and short class tables. No function changes: every row's own bytes are Fable.exe's before and after.

## 1. What changes

12 rows. 6 functions take another name; the others keep theirs and only call by better names. Shared headers: 1 edited, 0 new; see below.

**Own names.** The names are shortened (no `class`, no allocator); the exact spellings are in logs/C_SHAPETAB_1.tsv.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x00761BD0 | `NShape::CShape::~CShape(void)` | `NShape::CSubdivisionTriangle::~CSubdivisionTriangle(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00762440 | `NShape::CBasicShape::CBasicShape(long, CRetailVector<NShape::C3DVector> const &)` | `NShape::CBasicShape::CBasicShape(CTCShapeManager &, std::vector<C3DVector> const &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00762480 | `NShape::CBasicShape::~CBasicShape(void)` | `NShape::CBasicShape::~CBasicShape(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00762AB0 | `void CTCShapeManager::InitialiseFrom(CTCShapeManager const *)` | `void CTCShapeManager::InitialiseFrom(CTCShapeManager &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00765050 | `NShape::CShape::~CShape(void)` | `NShape::CClosedShapeBase::~CClosedShapeBase(void)` | FableWin.pdb, Ego_d.pdb |
| 0x00765B10 | `void * CBasicShape::ScalarDeletingDestructor(unsigned int)` | `void * NShape::CBasicShape::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |

**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe (calls to the rows above not repeated):

| Target | Name | Rows |
|---|---|---|
| 0x006F0810 | `std::vector<C3DVector>::vector<C3DVector>(std::vector<C3DVector> const &)` | 0x00762440, 0x00762AB0 |

**Not a plain rename.** The class tables of `NShape::CShape` (0x0126A208), `CClosedShapeBase` (0x0126A224), `CSubdivisionTriangle` (0x0126A240) and `CBasicShape` (0x0126A31C) have six slots in Fable.exe. Eight objects wrote one. A call through a missing slot would read the bytes behind the table. The kit has 12 rows.

**Class tables, slots before and after.** The length was read in Fable.exe. "Wrong slots" are the ones whose function has no home under the name in the table, or another home than Fable.exe's.

| Table | Class | Slots in Fable.exe | Slots at HEAD | Wrong slots at HEAD | Slots now | Wrong slots now | Rows |
|---|---|---|---|---|---|---|---|
| 0x0122D644 | `CPersistContext_TransferableComponentGenericType` | 2 | 2 | 0 | 2 | 0 | 0x00761F40 0x00762440 0x00762620 0x00762AB0 0x00764FC0 0x00765080 0x00765B10 |
| 0x0122DEFC | `CPersistContext_TransferableComponent<CCharString>` | 2 | 2 | 0 | 2 | 0 | 0x00761F40 0x00762440 0x00762620 0x00762AB0 0x00764FC0 0x00765080 0x00765B10 |
| 0x0122DF38 | `?$CPersistContext_TransferableComponent@J` | 2 | 2 | 0 | 2 | 0 | 0x00761F40 0x00762440 0x00762620 0x00762AB0 0x00764FC0 0x00765080 0x00765B10 |
| 0x0122DFE0 | `?$CPersistContext_TransferableComponent@M` | 2 | 2 | 0 | 2 | 0 | 0x00761F40 0x00762440 0x00762620 0x00762AB0 0x00764FC0 0x00765080 0x00765B10 |
| 0x0126A208 | `NShape::CShape` | 6 | 1, 6 | 0, 1 | 6 | 0 | 12 rows |
| 0x0126A224 | `NShape::CClosedShapeBase` | 6 | 1, 6 | 0, 1 | 6 | 0 | 10 rows |
| 0x0126A240 | `NShape::CSubdivisionTriangle` | 6 | 1, 6 | 0, 1 | 6 | 0 | 0x00761BD0 0x007634E0 0x00765370 |
| 0x0126A288 | `NShape::CTrack` | 6 | 6 | 0 | 6 | 0 | 0x00761F40 0x00762440 0x00762620 0x00762AB0 0x00764FC0 0x00765080 0x00765B10 |
| 0x0126A31C | `NShape::CBasicShape` | 6 | 1, 6 | 0, 1 | 6 | 0 | 0x00761F40 0x00762440 0x00762480 0x00762620 0x00762AB0 0x00764FC0 0x00765080 0x00765B10 |

**Renamed homes.** 6 homes change their name. All new names are in the PDBs.

| Row | Name before | Name now |
|---|---|---|
| 0x00761BD0 | `??1CShape@NShape@@QAE@XZ` | `??1CSubdivisionTriangle@NShape@@UAE@XZ` |
| 0x00762440 | `??0CBasicShape@NShape@@QAE@JABU?$CRetailVector@UC3DVector@NShape@@@@@Z` | `??0CBasicShape@NShape@@QAE@AAVCTCShapeManager@@ABV?$vector@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@@Z` |
| 0x00762480 | `??1CBasicShape@NShape@@QAE@XZ` | `??1CBasicShape@NShape@@UAE@XZ` |
| 0x00762AB0 | `?InitialiseFrom@CTCShapeManager@@QAEXPBV1@@Z` | `?InitialiseFrom@CTCShapeManager@@QAEXAAV1@@Z` |
| 0x00765050 | `??1CShape@NShape@@QAE@XZ` | `??1CClosedShapeBase@NShape@@UAE@XZ` |
| 0x00765B10 | `?ScalarDeletingDestructor@CBasicShape@@QAEPAXI@Z` | `??_GCBasicShape@NShape@@UAEPAXI@Z` |

**Deleting destructors.** 1 home of slot 0 had a made-up name and a hand-written body. The compiler writes this function beside the class table, and the file of another row of the class, mostly the constructor's, emits it now byte for byte as in Fable.exe. So each of these rows is a thin row of that file, without code of its own: 0x00765B10. The gate does not ask a HOME_CHANGE line for a deleting destructor.

**Local classes replaced by shared headers.** These rows wrote their own copies of classes that have a shared header, or that more than one row needs.

| Row | Local classes at HEAD that are gone | Local classes that stay |
|---|---|---|
| 0x00761BD0 | CRetailVector_pod CShape | none |
| 0x00761F40 | CTrack | none |
| 0x00762440 | C3DVector CBasicShape CRetailVector CShape | none |
| 0x00762480 | CBasicShape CRetailVector_counted CRetailVector_pod CShape SScalarTag __false_type | none |
| 0x00762AB0 | CBasicShape CPointVector CShape CSubdivisionPointer CSubdivisionVector CTCShapeManager | none |
| 0x00764FC0 | CRetailVector_pod CShape | none |
| 0x00765050 | CRetailVector_pod CShape | none |
| 0x00765080 | CClosedShapeBase CRetailVector_pod CShape | none |
| 0x00765370 | CClosedShapeBase CRetailVector_pod CShape CSubdivisionTriangle | none |
| 0x00765B10 | CBasicShape | none |

**Edited headers and new switches** (off by default, no change for a row that does not set them):

| Header | Switch | What it does | Rows that set it |
|---|---|---|---|
| engine/NShape_CClosedShapeBase.h | FABLE_RETAIL_NSHAPE_CSHAPE_GETPOINTSLIST | `GetPointsList`, by value, in the class (both PDBs) | 0x00762620 |

**0x007634E0 `CBasicShape::UpdateSubdivisions`** keeps its name and its own code. It is in the kit for the copy of the deleting destructor 0x00765370 in its object, which called the destructor of the class where Fable.exe has it and that of `CClosedShapeBase` expanded; the copy equals its home now. The keyword on the two empty destructors is needed for that and stands in this file only. No landed row is a thin row of this file.

**The rows change from local classes to the shared headers (not a plain rename).** The rows wrote stand-ins for `CShape`, `CClosedShapeBase`, `CBasicShape`, `CSubdivisionTriangle`, `CTCShapeManager` and the vectors. The shared headers of these classes were there already; only `GetPointsList` is new.

**Three copies of one destructor body are three destructors.** 0x00761BD0, 0x00764F70 and 0x00765050 have the same 43 bytes, and all were called `~CShape`. Their places tell them apart:

| Address | Name | Place in Fable.exe | Selection |
|---|---|---|---|
| 0x00761BD0 | `~CSubdivisionTriangle` | directly behind that class's constructor 0x00761B90 (it stores the table 0x0126A240) and before `CTrack`'s constructor 0x00761F40; Ego_r.pdb has the same order (#34, #35, #36 of tc_geometric_shapes.obj) | strong |
| 0x00764F70 | `~CShape` | before `CShape`'s deleting destructor 0x00764FC0; `CTrack`'s deleting destructor calls it; no row of this kit | pick-any, as at HEAD |
| 0x00765050 | `~CClosedShapeBase` | between that class's `GetType` 0x00765040 and its deleting destructor 0x00765080 | pick-any, as at HEAD |

`~CSubdivisionTriangle` is in both PDBs. `~CClosedShapeBase` has a name of its own in FableWin.pdb only; it stands there next to its deleting destructor (#59, #60 of tc_geometric_shapes.obj). Both PDBs mark the destructors of all four classes as written. The table address that all three functions store, 0x0126A208, is that of the innermost base `CShape`, not the class's own: the stores of the derived tables are dead and dropped. 0x00764F70 is called from 0x007650D9; the other two have no direct caller.

**One unit of three functions.** Fable.exe expands the constructor of `CBasicShape` (0x00762440) in `StatOnSerialise` (0x00762620) and in `CTCShapeManager::InitialiseFrom` (0x00762AB0). All three are ordinary functions of one source file, so they stand in the file of 0x00762620, and the other two rows are thin rows of it. 0x00761F40, the constructor of `CTrack`, is a thin row of that file too: NShapeCShape_StatOnSerialise_00762620.cpp needs the body in its own source file and so held a second strong definition of it, beside the one in NShapeCTrack_CTrack_00761f40.cpp. The one in NShapeCTrack_CTrack_00761f40.cpp goes away.

**0x00761B90, the constructor of `CSubdivisionTriangle`, has no row.** The file of 0x00761BD0 makes a copy of it for the class table; the copy has the bytes and the targets of Fable.exe.

**0x00762440** leaves behind the parameters `(long, const CRetailVector<C3DVector>&)` and the local vector and `C3DVector`. Both PDBs have `(CTCShapeManager&, const std::vector<C3DVector>&)`, as the constructor of `CTrack` has.

**0x00762AB0 `InitialiseFrom`** takes a reference in both PDBs (`QAEXAAV1@@Z`); the landed name had a const pointer. No landed row calls it by either name.

**Tests.** No test changes. The test of every row was run with the new text and passes.

**Comments.** The rows other than 0x00762620 have new head comments; notes on the local classes are gone.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse; better in 0x00761BD0, 0x00762440, 0x00762480, 0x00762AB0, 0x007634E0, 0x00764FC0, 0x00765050, 0x00765080, 0x00765370.
- Slot names against the homes: all 296 slots of the 9 class tables in the objects of the kit were read; the function at each address of Fable.exe has the same name in the table and in its own row (0 others, 0 slots without a row).
- No used copy in the objects of the 12 compiled rows differs from its home, the landed rows that run with the kit included.

## 3. Open work

- Rows outside the kit that still call one of these functions by another name (target: rows): 0x006F0810: 0x00762E10, 0x00953BC0, 0x00B12EF0, 0x00B21630, 0x00BD8B30.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 12.
- Behaviour tests (`logs/kit_tests.log`): 12 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 12 rows pass, 0 stop.
- Call targets (step 4c): C_SHAPETAB_1: 137 references, 0 BAD, 0 BAD VALUE, 1 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
- Row data (step 4d): C_SHAPETAB_1: 12 rows read, 9 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 12 row objects, 0 clashes; 10 new self names, 22 identical pick-any copies elsewhere, 0 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 0; NONAME lines 7, all the same: seven objects have the copy of 0x00765B10, which calls 0x00762480 by the name this kit gives it (`??1CBasicShape@NShape@@UAE@XZ`); the check compares with the name at HEAD.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_SHAPETAB_1 renamed homes 10 call sites 3 groups to look at 0
- Local classes (`local_models.py`): 12 sources, 0 new models, OK.
- Access letters against the PDBs (`access.py`): 289 names, 0 wrong.
- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): passed on this build (`logs/precheck.log`, last line).
- **Selection change (step 7d).** 1 home, 0x00761BD0, goes from pick-any to strong: 1 with the reason in TO_STRONG.tsv (0x00761BD0). 1 home, 0x00765B10, goes from strong to pick-any: 1 deleting destructor.
- Full gate, all steps, on this stage: GATES_PASS on a35d3b3cc1 (`logs/land_check.log`).

## Landing

- Queue subject: land: the shape classes write their whole class tables, 12 rows
- Body: CShape, CClosedShapeBase, CBasicShape and CSubdivisionTriangle of NShape had local copies in eight rows, whose objects wrote class tables of one slot where Fable.exe has six. The rows use the shared headers now, and every slot has the name of the PDBs.
