# C_PSC_1: the class tables of the particle components name retail's own functions

Account C kit (builder CB2), from plan C5, group PSC, first part: 18 rows, 3 shared headers, 10 names. Built with `respell_batch.py prep / build` (names in `logs/HAND.tsv`, edits in `logs/edits.patch`). Built at 5484e4f7bf. It needs no other open kit.

Three of the rows, 0x00AF2AF0, 0x00B15B20 and 0x00B17930, called 0x0099A300 by a wrong name. They call it `??1CBaseClassNonCopyable@@MAE@XZ` now. So the kit helps to close 0x0099A300, whose other callers are in the kits of builders CB1 and CB3.

## 1. What changes, and why

**Problem.** The constructor of a particle component stores the address of the class's function table, and the compiler writes that table into the same object. Several of these classes had only some of their virtual functions, so the table pointed at the base class's functions, or at functions that do not exist. In a link such a table is taken as readily as a right one, and every virtual call through it goes wrong.

**Edit.** engine/CPSCEmitterGeneric.h and engine/CPSCUpdateNormal.h now declare every virtual function of their class, in the order of retail's table and with the signatures and access of the PDBs. engine/NParticleEngine_CPSCOrbit.h drops a destructor that retail does not have and makes the empty constructor of COrbitState inline (FableWin 0x02F4F660; no body of its own in retail). The rows use these headers in place of partial classes of their own.

The declarations stand without a switch. Before, they stood behind switches in several places of the headers. Every other row that includes one of the three headers, 33 rows, was compiled before and after (`logs/HEADER_INCLUDERS.txt`, which also has 0x00B0FB40 and 0x00B1B380, where only the test includes them). 31 objects are the same. The other two, 0x00B0CA90 (~CPSCUpdateNormal) and 0x00B0F990 (its deleting destructor), hold a copy of the class's table 0x0129FC1C; its slots name retail's functions now, where 10 said _purecall and 9 named a base class. Their text and code do not change, and they belong to the kit for their table.

The build carries the including rows along, because the text that the compiler sees changes. Ten of their tests define the classes' functions themselves and did not compile or link against the complete classes. They have stubs for the new functions now, and the lines for the destructor and constructor that CPSCOrbit no longer declares are gone: 0x00AF2620, 0x00B0F210, 0x00B0FB40, 0x00B131E0, 0x00B158A0, 0x00B16AA0, 0x00B17030, 0x00B17410, 0x00B17910 and 0x00B1B380. What they check is the same. The test of 0x00AF2620 had a class of its own; it uses the shared header now and reads the members at their addresses.

**Result.** The tables in these rows had 62 wrong slots before, and one table had only 2 of its 32 slots (`vtgate2.py` on the objects of 5484e4f7bf). Now all slots of all ten objects with tables are right.

**Names.** Each address stands in the class's table at the slot of that name.

| Row | Name now | PDBs |
|---|---|---|
| 0x00AF2A30 | CPSCBase::AddToBoundingSphere | Ego_r, FableWin |
| 0x00AF2AC0 | CPSCBase::ClearAllPrimitives | FableWin only |
| 0x00AF2AF0 | CPSCBase, scalar deleting destructor | FableWin only |
| 0x00B0FBE0 | CPSCEmitterGeneric::GetComponentCost | Ego_r, FableWin |
| 0x00B15B20 | CPSCEmitterGeneric, scalar deleting destructor | Ego_d only |
| 0x00B16210 | CPSCOrbit::GetComponentCost | Ego_r, FableWin |
| 0x00B17910 | CPSCOrbit::GetGUIName | Ego_r, FableWin |
| 0x00B17930 | CPSCOrbit, scalar deleting destructor | FableWin only |
| 0x00B17990 | CPSCAttractor::GetComponentCost | Ego_r, FableWin |
| 0x00B18060 | CPSCAttractor::DatabaseCopy | Ego_r, FableWin |

A name that stands in one PDB counts as proven; the table notes it. All classes are in the namespace NParticleEngine.

**Rows that only include another row.** Three rows are functions that the compiler makes itself. Each now includes the row of the class's constructor (its unit) and has no code of its own.

| Row | Function | Place of the address | Unit |
|---|---|---|---|
| 0x00AF2AF0 | CPSCBase, scalar deleting destructor | slot 0 of 0x0129F3F4 | 0x00AF2620 |
| 0x00B15B20 | CPSCEmitterGeneric, scalar deleting destructor | slot 0 of 0x012A002C | 0x00B103F0 |
| 0x00B17930 | CPSCOrbit, scalar deleting destructor | slot 0 of 0x012A0374 | 0x00B16EB0 |

For each of the three, the function in the row's object is byte-equal to retail. The target of every call and every table store in the object was compared with Fable.exe as well (gate steps 4c and 4d, run ahead); none is wrong.

**GFPackFloat (0x00AF8D50) turns pick-any.** 0x00B15B20 includes the constructor's row, whose object holds a copy of this inline function, and its row allowed no second copy; the link would stop. Six landed objects had such a copy already.

- FableWin lists the function in psc_render_sprite.obj. 0x00B103F0 and 0x00B13530, in psc_emitter_generic.obj, have it expanded, and nothing in Fable.exe calls it (`logs/INLINE_GFPackFloat.txt`: INLINE). The address is on the list of `home_change.py`; HOME_CHANGE.tsv has the line.
- The row uses the shared engine/GFPackFloat.h now in place of a second text of the same function. A small function in an unnamed namespace makes the object hold it; a comment says that it is not retail's.
- All six copies are identical to it (`logs/GFPACKFLOAT_COPIES.txt`).

**0x00B0A060 (~CPSCSplineBase) loses wrong copies.** The class CPSCBase in this row declared no constructor, so the compiler made one of 18 bytes; retail's 0x00AF2620 has 29. The row declares it now. The wrong copy, two wrong function tables and their deleting destructors leave the object. The row also defines the constructor ??0CPSCSplineBase@NParticleEngine@@QAE@XZ, so that the compiler makes the destructor. That body was empty, 41 bytes; it has the text of the constructor's own row 0x00B21530 now and is byte-equal to retail (112 bytes). The row's own table 0x012A0B14 had 2 of its 32 slots; the row's classes CPSCBase and CPSCSplineBase declare every virtual function of the PDBs now, and all 32 slots are right. The two classes stay in the row: engine/CPSCSplineBase.h declares the destructor, which retail leaves to the compiler, and account B edits that header. The row's own function is unchanged. The second strong definition of that name stays, as at HEAD: 0x00B21530 and 0x00B0A060 both define it. It goes when 0x00B0A060 becomes a thin row of 0x00B21530, in the later kit with the CPSCSplineBase rows (0x00B202C0, 0x00B21530, 0x00B215A0, 0x00B230C0).

**COMDAT selection.** Four rows turn pick-any: the deleting destructors 0x00AF2AF0, 0x00B15B20 and 0x00B17930, as the compiler emits every such function, and 0x00AF8D50. The selection of the other 14 rows is as before.

**One forced inline.** 0x00B0C9C0, the constructor of CPSCUpdateNormal, writes the class's deleting destructor into its object. Retail's (0x00B0F990) has the destructor expanded. The compiler does that here only with `FABLE_FORCEINLINE` on the destructor body in the class, so there is an opt-in for this one row (`FABLE_RETAIL_CPSCUPDATENORMAL_DTOR_FORCEINLINE`). Without it the copy is 30 bytes and calls the destructor; with it the copy equals 0x00B0F990. The compiler's inline limits do not help: /d2inlS20, S100, S400, /d2inlT100, T400 and T2000 all leave the copy at 30 bytes.

**A pointer cast.** DatabaseCopy of CPSCAttractor receives a `const CPSCBase&` in both PDBs and copies the members of its own class. The row casts it down with `static_cast`, which adds no code.

## 2. Evidence

- Each row was compiled at HEAD and with the kit. The row's own function is byte-equal in all 18.
- Every table was compared slot by slot with Fable.exe (`vtgate2.py`); every object with a table passes.
- Every new or changed copy of a function that has a landed row was compared with Fable.exe. None that the kit adds or changes differs.

**Copies that differ from retail before and after.** The 18 rows of the kit have none. Five of the carried rows hold ten such copies; their objects at HEAD have the same ones, and this kit does not change them. "Used" means that code in the same object calls the copy.

| Row | Function (home) | Bytes: copy, retail | Used | Selection |
|---|---|---|---|---|
| 0x00B0D360 | CPersistContext::Transfer of C3DVector with a default (0x004859AD) | 248, 153 | yes | pick-any |
| 0x00B0D360 | CPersistContext::Transfer of C3DVector (0x00485B44) | 52, 40 | no | pick-any |
| 0x00B10360 | CPSCEmitterGeneric::GenerateParticle (0x00B10B10) | 3948, 4276 | no | strong |
| 0x00B122C0, 0x00B13530 | copy constructor of CArray of C3DVector (0x006F0810) | 19, 137 | no | pick-any |
| 0x00B122C0, 0x00B13530 | operator= of CArray of C3DVector (0x0075B8D0) | 19, 276 | no | pick-any |
| 0x00B13530 | CCountedPointer of CCardinalSpline::ReleaseData (0x0075F060) | 53, 53 | no | pick-any |
| 0x00B17030 | CPersistContext::Transfer of unsigned long (0x004106F0) | 216, 208 | yes | pick-any |
| 0x00B17030 | CPersistContext::Transfer of long (0x00410BE0) | 216, 208 | yes | pick-any |

## 3. Checks

- Build: 51 rows proven (18 of the kit, the rest carried with the headers), 0 lines left. Behaviour tests: 51 PASS (`logs/kit_tests.log`).
- Pre-check with LAND_PRE=1 (`logs/precheck.log`): passed.
- Full gate: `logs/land_check.log`.

**Outside copies.** Eleven copies of the kit's functions stand in landed objects outside the kit (gate step 6b). All are identical to their homes; `OUTSIDE_COPIES.txt` is empty.

**Not here, open.** The rows of CPSCLight (0x00B1A640, 0x00B1AE40, 0x00B1AE90, 0x00B1AEB0) were planned here. Their objects hold copies of CEnginePrimitiveHandle's constructor and destructor, whose rows allow no second copy; those rows have to be cured first. 0x00B18760 waits for the constructor 0x00B18020 (account A). 0x00B09360 and 0x00B0A140, and the rows of CPSCSpline and CPSCSplineBase, follow in later kits. engine/CPSCBase.h is not changed.

**Changed `// Leaf:` comments.** They follow the names of the kit. A full name in place of a short one: 0x00B0C9C0, 0x00B17910 and 0x00B18060. A new line: 0x00AF2A30, 0x00AF2AC0, 0x00AF2AF0, 0x00B0FBE0, 0x00B15B20, 0x00B16210, 0x00B16EB0, 0x00B17930 and 0x00B17990. No `// Flags:` line changes.

## Landing

- Queue subject: land: class tables of the particle components name retail's functions
- Body: 18 rows, most of them of the particle components CPSCBase, CPSCEmitterGeneric, CPSCOrbit, CPSCUpdateNormal and CPSCAttractor. The classes now declare every virtual function in retail's order, 10 functions get their PDB names, and three callers of 0x0099A300 use its PDB name. 31 other rows that include the three changed headers compile to the same objects.
