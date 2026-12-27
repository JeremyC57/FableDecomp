# C_ANIMPHYS_1: animation, mesh file and physics classes with their whole class tables (12 tables)

Account C kit (second builder machine): animation, mesh files and physics from the list of wrong class tables. 31 rows, 4 changed headers of `engine/`, no new header. Built with `respell_batch.py prep / build` at c872c59974, gated at 44c94007f6.

**On top: what needs reading**

- **A real fault is cured in 0x00A86CD0 (`CIPhysicsFacesSegmentBase::Create`).** Its object held a stand-in of 26 bytes under the real name of `Calculate` 0x00A868C0, and used it. The copy is pick-any, so a link could take it for the real function; the faces of every larger mesh would then be split wrongly. `CalculateDividingPlane` 0x00A86110, `Calculate` and `Create` stand in one source file now, each with its real body. No other landed row holds a stand-in of `Calculate` or `CalculateDividingPlane`; the others only call them.
- **A second fault of the same kind is cured in 0x00A4EE10 (`C3DAnimation2`'s constructor).** Its object used a copy of `CCountedPointer<CSimpleMemoryPool>::DeleteData` of 8 bytes that only freed the memory. Fable.exe's 0x00A51180 calls the pool's deleting destructor. A link that took the short copy would never end a pool. With the shared pool class the copy is equal.
- **A third one is cured in 0x00AC56F0 (`C3DMeshFileEngineMaterialChunk`'s constructor).** The deleting destructor in its object left out the pointer to the map names at +0x34. Fable.exe's destructor 0x00A9D270 gives it up. With the short copy the map names would stay in memory.
- **Three homes other than deleting destructors go from strong to pick-any: 0x00A87140, 0x00AC5190 and 0x00ACED20:**
  - 0x00AC5190 and 0x00ACED20 are constructors that the class records of Ego_r.pdb and FableWin.pdb mark as compiler-generated.
  - 0x00A87140 is `~CPhysicsFacesSegmentLeaf`. In Ego_r.pdb's `lib_physics_mesh_segment.obj` the destructor of the sister class `CPhysicsFacesSegmentBranch` is number 3, among the file's own functions; the leaf's destructor is not listed at all, only its deleting destructor as number 18. Fable.exe shows the same: `~Branch` 0x00A85FF0 stands among the own functions, `~Leaf` 0x00A87140 behind the deleting destructor 0x00A87120. FableWin.pdb's order proves nothing here, because it has `~Branch` behind its deleting destructor too.
- **Five deleting destructors go from strong to pick-any,** which is their nature: 0x00A47020, 0x00A87120, 0x00AC61F0, 0x00AC6290, 0x00AD88C0.
- **21 thin rows (`OPTION_S.tsv`), 16 of them new.** Five of the new ones take the flag of their parent's file, and the flag comes with that file (`CATALOG_EDITS.tsv`): 0x00A86110 and 0x00A86CD0 `/d2inlT52` (as the landed 0x00A868C0); 0x00AC6AE0, 0x00ACED20 and 0x00AD88C0 `/Gr` (as the landed 0x00ACE600). The parents 0x00AC5770 and 0x00ACE600 do not change.
- **Five landed thin rows are in the kit without a change of text, name or flag:** 0x00A86B10, 0x00A86B30, 0x00A86F60 and 0x00A870F0 (parent 0x00A85FF0), and 0x00AA4990 (parent 0x00AA4710). Their parent changes, so their object changes. Their own functions stay equal.
- **0x00A55400 is the compiler's thunk** to `C3DAnimation2`'s deleting destructor, for a pointer to the part at +0x2C. Its name is the one that VC7.1 gives it for the class at Fable.exe's offsets. The PDBs have the thunk with the offsets of their larger class. About 90 landed rows are such thunks.
- **No new `__declspec(noinline)`.** The one that 0x00A87140 needs stands in `engine/CPhysicsFacesSegmentLeaf.h` at HEAD.

## 1. What changes, and why

**Problem.** These rows had local classes that listed only one or two of the virtual functions, invented one, or put them in another order. The compiler then writes a class table that is too short, too long or in the wrong order, and a link may take it for the right one.

**Change.** The rows use the shared headers, or they are thin rows of a file that has the whole class.

| Table | Class | Rows | Slots |
|---|---|---|---|
| 0x0129D498 | `C3DSkeletalMorph` | 0x00A44EB0, 0x00A47020 | 1 |
| 0x0129D548 | `C3DAnimation2`, part `C3DAnimationStats` | 0x00A4EE10, 0x00A4EEC0 | 7 |
| 0x0129D534 | `C3DAnimation2`, part `CMovableResource` | 0x00A4EE10, 0x00A4EEC0, 0x00A55400 | 4 |
| 0x0129B860 | `CMovableResource` | 0x00A4EE10, 0x00A4EEC0, 0x00BD9FD0 | 4 |
| 0x0129DC68 | `CPhysicsMesh` | 0x00A6DA40 | 2 |
| 0x0129DE70 | `CIPhysicsFacesSegmentBase` | 0x00A85F90, 0x00A85FF0, 0x00A868C0, 0x00A86CD0, 0x00A87140 | 5 |
| 0x0129DEA4 | `CPhysicsFacesSegmentLeaf` | 0x00A85FF0, 0x00A868C0, 0x00A86CD0, 0x00A87120, 0x00A87140 | 5 |
| 0x0129E144 | `C3DAnimFileXAllocationSizeChunk` | 0x00AA4710 | 11 |
| 0x0129E194 | `C3DAnimFileXSequenceChunk` | 0x00AA46B0, 0x00AA4710, 0x00AA49F0 | 11 |
| 0x0129EFBC | `C3DMeshFileEngineMaterialChunk::CMapFilenames` | 0x00AC5190, 0x00AC53F0, 0x00AC61F0 | 2 |
| 0x0129EFC8 | `C3DMeshFileEngineMaterialChunk` | 0x00AC53F0, 0x00AC56F0, 0x00AC6290 | 11 |
| 0x0129F048 | `C3DOptimisedMeshBase` | 0x00AC6AE0, 0x00ACED20, 0x00AD88C0 | 3 |

- **Changed headers, each by one switch that is off by default:** `CIPhysicsFacesSegmentBase.h` (declaration of the static `Create`), `C3DAnimFileXSequenceChunk.h` and `C3DAnimFileXAllocationSizeChunk.h` (the constructor stands in the class; no destructor is declared, because Ego_r.pdb and FableWin.pdb mark it as the compiler's), and `C3DAnimFileXLoader.h` (no destructor declared, for the same reason).
- **The deleting destructor of `C3DAnimFileXLoader`,** a copy in the objects of 0x00AA46B0, 0x00AA4710, 0x00AA4990 and 0x00AA49F0, calls `~C3DAnimFileLoader` 0x00A996D0, as Fable.exe does. The compiler's destructor of the derived class has nothing of its own to do and sets no class table, so VC7.1 expands it to the call of the base class's destructor. At HEAD the class declared a destructor, and the copies in 0x00AA4710 and 0x00AA4990 called a `~C3DAnimFileXLoader` that no landed row defines. The other landed objects were not read one by one. 13 landed sources were compiled and their symbols read: those that name the class in their own text, and the thin rows of such a file. Only 0x00AA4710 and 0x00AA4990 have the name. Another object can have it only if its source sees the complete class, and that needs a local class of this name or `C3DAnimFileXLoader.h`, which only 0x00A24D70 and 0x00A26AD0 include (both are among the 13).
- **Seven rows get their real name:** 0x00A47020, 0x00A55400, 0x00A87120, 0x00A87140, 0x00AC61F0, 0x00AC6290, 0x00AD88C0. The last one had an invented class `CLoadedMesh`; the type record of its class table 0x0129F05C says `QuadricOptimiserInternals::COptimisedMesh`. Every name is in Ego_r.pdb, FableWin.pdb and Ego_d.pdb, but for 0x00A55400 (above) and 0x00A87140 (FableWin.pdb and Ego_d.pdb). No landed row outside the kit uses one of the old names.
- **0x00AC5260 joins the kit** because it and 0x00AC53F0 both defined `CalculateMapFlags` as a strong function, which no link accepts. It is a thin row now.
- **0x00A868C0 calls 0x009B4A20 as `std::vector<unsigned short>::push_back`,** the name of the landed row there; before it was `CArray<unsigned short>::push_back`.

**Records.** `LABELS.tsv`, `MANIFEST_RELABEL.tsv`, `ORACLE_EDITS.tsv`: the names of 0x00A55400 and 0x00AD88C0. `VT_GONE.tsv`: tables of invented classes that the rows no longer write. `EXPECTED_MOVES.tsv` has one line added by hand: 0x00A555C0, `C3DAnimation2`'s deleting destructor, goes from `split_fixable` to `agree_pdb`, because the invented name that 0x00A55400 used for it is gone.

## 2. Evidence

- Slots and lengths were read from Fable.exe by the builder's table check and by gate step 6 on the finished objects: 28 OK, 3 BETTER.
- Copies: C's reader found no copy that differs from its home in any object, used or unused.
- Header readers with the switches off: 72 rows can reach one of the four headers. Their text and that of their tests after the preprocessor is the same before and after, values of `__LINE__` included. They were not compiled.
- Checks before the gate, with the kit applied at c872c59974: pre-check PASS; step 4: 38 of 38 rows; step 4c: 204 references, 0 BAD, 2 calls whose name is not that of the home (0x00A55400 jumps to 0x00A555C0 under the name with `??_E`, the home has `??_G`; 0x00AC53F0 calls `C3DMeshFileMaterialChunk::HasExtendedProperties` 0x00ABFCD0, whose landed row has the class name `C3DMeshFileMaterialChunk_Methods`); step 4d: 31 rows, 0 differ; step 6b: exit code 0, 0 clashes, 3 strong copies as at HEAD; step 7b (link of the owners' new objects): 0 symbols defined twice that HEAD does not have.
- Behaviour tests, `logs/kit_tests.log`: 31 rows, 0 not PASS. Each of the 31 rows has a new test that links the row's own object; thin rows are tested through their parent's file.
  - The segment functions run on small meshes. 40 faces stay one leaf and 41 are split; the face that crosses the plane is in both lists; the plane is compared with values worked out by hand. With the old object of 0x00A86CD0 the test fails: 40 faces that belong in one leaf are split.
  - Two more tests show a cured fault with HEAD's object: 0x00A4EE10 (the pool is not ended) and 0x00AC56F0 (the count of the map names does not go down). HEAD's object calls names that exist nowhere, so for this run they were left open in the link; the lines of the test that fail come before the first call of one of them.
  - 15 deliberate errors, each in a copy of a row: all 15 tests failed.
  - The callees are stand-ins, so the tests say nothing about them.

## 3. Not checked

- The order of functions in a linked image.

## Used copies that call a name without a home (NONAME, `usedcopies.py`)

10 in 10 rows. The bytes of the copy equal Fable.exe. The column "Fable.exe calls" has the names of HEAD: this kit gives the home 0x00A87140 the name that the copies call. Each object has a copy of the function itself, compiler-made and equal to Fable.exe.

| Row | Copy | It calls | Fable.exe calls | At HEAD already |
|---|---|---|---|---|
| 0x00A85F90 | `??_GCPhysicsFacesSegmentLeaf@@MAEPAXI@Z` | `??1CPhysicsFacesSegmentLeaf@@MAE@XZ` | 0x00A87140 `??1CPhysicsFacesSegmentLeaf_Retail@@UAE@XZ` | **no** |
| 0x00A85FF0 | `??_GCPhysicsFacesSegmentLeaf@@MAEPAXI@Z` | `??1CPhysicsFacesSegmentLeaf@@MAE@XZ` | 0x00A87140 `??1CPhysicsFacesSegmentLeaf_Retail@@UAE@XZ` | yes |
| 0x00A86110 | `??_GCPhysicsFacesSegmentLeaf@@MAEPAXI@Z` | `??1CPhysicsFacesSegmentLeaf@@MAE@XZ` | 0x00A87140 `??1CPhysicsFacesSegmentLeaf_Retail@@UAE@XZ` | **no** |
| 0x00A868C0 | `??_GCPhysicsFacesSegmentLeaf@@MAEPAXI@Z` | `??1CPhysicsFacesSegmentLeaf@@MAE@XZ` | 0x00A87140 `??1CPhysicsFacesSegmentLeaf_Retail@@UAE@XZ` | **no** |
| 0x00A86B10 | `??_GCPhysicsFacesSegmentLeaf@@MAEPAXI@Z` | `??1CPhysicsFacesSegmentLeaf@@MAE@XZ` | 0x00A87140 `??1CPhysicsFacesSegmentLeaf_Retail@@UAE@XZ` | yes |
| 0x00A86B30 | `??_GCPhysicsFacesSegmentLeaf@@MAEPAXI@Z` | `??1CPhysicsFacesSegmentLeaf@@MAE@XZ` | 0x00A87140 `??1CPhysicsFacesSegmentLeaf_Retail@@UAE@XZ` | yes |
| 0x00A86CD0 | `??_GCPhysicsFacesSegmentLeaf@@MAEPAXI@Z` | `??1CPhysicsFacesSegmentLeaf@@MAE@XZ` | 0x00A87140 `??1CPhysicsFacesSegmentLeaf_Retail@@UAE@XZ` | **no** |
| 0x00A86F60 | `??_GCPhysicsFacesSegmentLeaf@@MAEPAXI@Z` | `??1CPhysicsFacesSegmentLeaf@@MAE@XZ` | 0x00A87140 `??1CPhysicsFacesSegmentLeaf_Retail@@UAE@XZ` | yes |
| 0x00A870F0 | `??_GCPhysicsFacesSegmentLeaf@@MAEPAXI@Z` | `??1CPhysicsFacesSegmentLeaf@@MAE@XZ` | 0x00A87140 `??1CPhysicsFacesSegmentLeaf_Retail@@UAE@XZ` | yes |
| 0x00A87140 | `??_GCPhysicsFacesSegmentLeaf@@MAEPAXI@Z` | `??1CPhysicsFacesSegmentLeaf@@MAE@XZ` | 0x00A87140 `??1CPhysicsFacesSegmentLeaf_Retail@@UAE@XZ` | **no** |

## Copies that differ from their landed function at HEAD already

None in the rows of this kit.

## Landing
- Queue subject: `land: animation, mesh file and physics classes with their whole class tables (C_ANIMPHYS_1)`
- Body: `31 rows of the animation, mesh file and physics classes had local classes, and the class tables in their objects were short, long or in the wrong order. They use the shared headers now. CIPhysicsFacesSegmentBase::Create no longer carries a stand-in for Calculate. Seven functions get their real names. No row's own function changes a byte.`
