# C_MISSROWS_1: twelve functions of Fable.exe that had no row, 30 rows, twelve of them new

Account C link-first kit, from the notes on functions without a row. No function changes: every row's own bytes are Fable.exe's before and after.

**On top: what needs reading**

- **One test outside the new rows gets a line**, that of 0x00A25970; its source does not change. This test includes the source of 0x00A4C1C0 after it has read engine/C3DAnimation2.h, and that source now defines two functions which the header declares only behind the switch FABLE_RETAIL_C3DANIMATION2_ALLOCATION. The new line defines the switch. Without it five landed tests that are built from this text, 0x00A25970, 0x00A25B20, 0x00A265B0, 0x00A26290 and 0x00A5C5E0, and that of 0x00A4C1C0 no longer compile. The rows 0x00A25B20, 0x00A265B0 and 0x00A26290 come along for this reason only: their tests include that of 0x00A25970. Neither their sources nor their tests change; they are built and tested again.
- **Twelve new rows** (NEW_ROWS.tsv). Two landed rows, 0x00A4C1C0 and 0x00A5C570, change their text and not their bytes. Twelve more landed rows, 0x00A5C5C0 to 0x00A5C9B0, come along only because the file they include, that of 0x00A5C570, gets three comment lines corrected, with no code change; they are built and proven again.
- **Where the `bytes` column comes from.** The script that writes it (column.py) takes the bytes of our own compiled object and fills the address fields of calls and data from self_symbols.tsv and reloc_bindings.tsv; it does not open Fable.exe. The comparison with Fable.exe is a step of its own, and where it had differed the C++ would have been mended, never the column.
- **Two names stand in no PDB in this form**, 0x00AF1D70 and 0x00AF1E50, helpers of STLport; both have a line in DESCRIPTIVE.tsv.

## 1. What changes

30 rows. 0 functions take another name; the others keep theirs and only call by better names. Shared headers: 1 edited, 0 new; see below.


**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe :

| Target | Name | Rows |
|---|---|---|

**Not a plain rename.** The twelve functions stand in gaps of the manifest: no row, no name, no test. The kit has 30 rows.

**Class tables, slots before and after.** The length was read in Fable.exe. "Wrong slots" are the ones whose function has no home under the name in the table, or another home than Fable.exe's.

| Table | Class | Slots in Fable.exe | Slots at HEAD | Wrong slots at HEAD | Slots now | Wrong slots now | Rows |
|---|---|---|---|---|---|---|---|

**Edited headers and new switches** (off by default, no change for a row that does not set them):

| Header | Switch | What it does | Rows that set it |
|---|---|---|---|
| engine/C3DAnimation2.h | FABLE_RETAIL_C3DANIMATION2_ALLOCATION | C3DAnimation2.h: declares SetAllocationCapacity and GetAllocationSize | 0x00A4C1C0 |

**How the twelve were found.** While landed kits were read, three things led to them: a landed object holds a copy of a function that has no home (0x00A5C6B0, 0x00A5C700, 0x00761B90 and the four constructors 0x0067F590, 0x0067F5A0, 0x0067F6D0, 0x0067F730); a call to a landed function comes from an address without a row (0x00AF1D70, 0x00AF1E50 and 0x00AF1FD0 call 0x00AF1CE0); a jump to a landed function stands behind a landed row (0x00A4C1D0, 0x00A4C1E0).

**Nothing in Fable.exe refers to them.** The file was searched for the address of each as a stored value in every section, and .text for every call, jump and conditional jump, long or short, whose target would be one of the twelve: no hit. The linker kept them because their files were linked whole or because the compiler wrote a copy beside the expanded code.

**The twelve, one by one.** "Strong" is a function that its source file defines; "pick-any" is one that the compiler writes wherever it is needed. The source lines are FableWin.pdb's (srclines.py).

| New row | Function | Bytes | Name stands in | Source line | Kind | File that holds the code |
|---|---|---|---|---|---|---|
| 0x00A4C1D0 | `C3DAnimation2::SetAllocationCapacity(unsigned long)` | 8 | all three PDBs | lib_3d_animation_2.cpp 908-910 | strong | 0x00A4C1C0 |
| 0x00A4C1E0 | `C3DAnimation2::GetAllocationSize() const` | 8 | all three PDBs | lib_3d_animation_2.cpp 916-918 | strong | 0x00A4C1C0 |
| 0x00A5C6B0 | `CSimpleMemoryPool::CMemoryBlock::CMemoryBlock(unsigned char *, unsigned long)` | 40 | all three PDBs | lib_simple_memory_pool.cpp 225-228 | strong | 0x00A5C570 |
| 0x00A5C700 | `CSimpleMemoryPool::Free(void *)` | 30 | all three PDBs | lib_simple_memory_pool.cpp 64-73 | strong | 0x00A5C570 |
| 0x0067F590 | `NHitLocations::CPhysicalPrimitiveBase::CPhysicalPrimitiveBase()` | 9 | FableWin.pdb, Ego_d.pdb | none: made by the compiler | pick-any | 0x0067F790 |
| 0x0067F5A0 | `NHitLocations::CPhysicalPrimitiveMesh::CPhysicalPrimitiveMesh()` | 9 | FableWin.pdb, Ego_d.pdb | none: made by the compiler | pick-any | 0x0067F790 |
| 0x0067F6D0 | `NHitLocations::CPhysicalPrimitiveSphere::CPhysicalPrimitiveSphere()` | 16 | FableWin.pdb, Ego_d.pdb | none: made by the compiler | pick-any | 0x0067FDB0 |
| 0x0067F730 | `NHitLocations::CPhysicalPrimitiveCylinder::CPhysicalPrimitiveCylinder()` | 16 | FableWin.pdb, Ego_d.pdb | none: made by the compiler | pick-any | 0x0067FDD0 |
| 0x00761B90 | `NShape::CSubdivisionTriangle::CSubdivisionTriangle(CTCShapeManager &, std::vector<C3DVector> const &)` | 59 | all three PDBs | tc_geometric_shapes.cpp 887-890 | pick-any | 0x00761BD0 |
| 0x00AF1D70 | `std::__copy_ptrs(first, last, result, __false_type)` of CParticleEmitterInfo | 20 | none | STLport stl/_algobase.h | pick-any | its own |
| 0x00AF1E50 | `std::vector<CParticleEmitterInfo>::erase(first, last)` | 57 | none in this form | STLport stl/_vector.h | pick-any | 0x00AF15B0 |
| 0x00AF1FD0 | `std::vector<CParticleEmitterInfo>::clear()` | 49 | FableWin.pdb, Ego_d.pdb | STLport stl/_vector.h | pick-any | 0x00AF15B0 |

**0x00761B90 stays pick-any although its lines stand in a .cpp file.** 0x007634E0, `UpdateSubdivisions`, has it expanded, and its object holds a copy of it. So the body stays in engine/NShape_CSubdivisionTriangle.h, where HEAD has it.

**Three helpers of the list of emitters.** Fable.exe is built with STLport 4.6; the PDBs are of programs with another library. That library has a `clear()` with the same signature, so the name of 0x00AF1FD0 stands in two PDBs. Its `erase` takes and gives iterator classes, where STLport's iterator is a pointer. It has no `__copy_ptrs`. So the names of 0x00AF1D70 and 0x00AF1E50 cannot stand in a PDB; they are what STLport's text gives for this element, and the callees 0x00AF1CE0 and 0x00AF1D90 are landed under the names for the same element.

**0x00AF1D70 has a file of its own.** It asks for the one instance of STLport's template with an explicit instantiation. The shared header writes `__copy_ptrs` as a function of its own only behind the switch FABLE_RETAIL_STLP_COPY_PTRS_FALSE_NOINLINE, which HEAD has.

**Eleven of the new files are thin:** they include the file that holds the code. engine/C3DAnimation2.h declares the two functions of the animation behind a switch; the row 0x00A4C1C0 sets it.

**Tests.** Each of the twelve has a test that links its object and calls the function by an alternate linker name; a call that is not expected stops the test. 22 controls were run, each with one error in the function or in the shared header that holds its body, at least one for each of the twelve, and the tests failed on every one of them. The tests of the fourteen landed rows with a changed text do not change; that of 0x00A25970 gets the line named on top.

**Comments.** The head comment of 0x00A4C1C0 names the two functions it holds now; the comments in 0x00A5C570 that said "no row yet" are gone.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Descriptive names: 2, each with its basis in DESCRIPTIVE.tsv.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse.
- Slot names against the homes: all 73 slots of the 5 class tables in the objects of the kit were read; the function at each address of Fable.exe has the same name in the table and in its own row (0 others, 0 slots without a row).
- No used copy in the kit's objects differs from its home.
- Unused copies that differ from their home, the same as at HEAD: nothing in the object refers to them (open work):
  - `?_M_increment@?$_Rb_global@_N@std@@SAPAU_Rb_tree_node_base@2@PAU32@@Z` (home 0x004292C0) in 0x00A25970, 0x00A25B20

## 3. Open work

- Eight more functions without a row were seen near other kits and are not touched here: 0x009EA4B0, 0x00A64190, 0x009EA4D0, 0x009EA4E0, 0x009EA560, 0x009EA580, 0x009EA590, 0x008D6440.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 30.
- Behaviour tests (`logs/kit_tests.log`): 30 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 16 rows pass, 0 stop.
- Call targets (step 4c): C_MISSROWS_1: 43 references, 0 BAD, 0 BAD VALUE, 0 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
- Row data (step 4d): C_MISSROWS_1: 30 rows read, 0 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 30 row objects, 0 clashes; 12 new self names, 16 identical pick-any copies elsewhere, 0 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 0; NONAME lines 0.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_MISSROWS_1 renamed homes 12 call sites 0 groups to look at 0
- Local classes (`local_models.py`): 14 sources, 0 new models, OK.
- Access letters against the PDBs (`access.py`): 98 names, 0 wrong.
- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): passed on this build (`logs/precheck.log`, last line).
- **Selection change (step 7d).** No home changes.

## Landing

- Queue subject: land: twelve functions that had no row: two of C3DAnimation2, two of CSimpleMemoryPool, five constructors and three helpers of the emitter list (30 rows, twelve of them new)
- Body: Fable.exe holds twelve small functions that nothing in it calls and that had no row: SetAllocationCapacity and GetAllocationSize of C3DAnimation2, a constructor of CSimpleMemoryPool::CMemoryBlock and CSimpleMemoryPool::Free, the default constructors of four CPhysicalPrimitive classes, the constructor of NShape::CSubdivisionTriangle, and erase, clear and __copy_ptrs of the vector of CParticleEmitterInfo. Ten of them stood in the objects of landed files already; two get a body in the file of 0x00A4C1C0. Each has a test that runs the function of its object.
