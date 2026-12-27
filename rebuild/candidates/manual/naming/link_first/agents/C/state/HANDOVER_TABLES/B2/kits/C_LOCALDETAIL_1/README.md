# C_LOCALDETAIL_1: repeated meshes of the local details on the shared headers, with the shared class of their description

Account C kit (second builder machine). 7 changed rows and one that comes along, three changed headers of `engine/`, two new. Built with `respell_batch.py prep / build` at 929e2b3ab5, gated at 3364ed7b55. It is what was left of the draft C_PRIMHOMES_1; the rest of that draft landed in C_PRIMTAB_3 and other kits.

**On top: what needs reading**

- **One function gets its real name:** 0x00BF9BC0 is `?SetupPrimitiveDesc@CLocalDetailPrimitiveRepeatedMesh@@AAE?AUCAddMeshDesc@NEnginePrimitiveManagerRepeatedStaticMeshes@@XZ`, private, in Ego_r.pdb, FableWin.pdb and Ego_d.pdb. It was a member of a class `RepeatedMeshView` that nobody has. Its only callers, 0x00BF9CC0 and 0x00BFABA0, are in the kit.
- **0x00BF9CC0 calls 0x00BFB750 by its real name,** `GFDataIsInsideBlock<C4DVector*>`, instead of a free function `IsObjectOffsetsInRange`. The binding line of the old name goes (`TABLE_CHANGES.tsv`).
- **New header `NEnginePrimitiveManagerRepeatedStaticMeshes_CAddMeshDesc.h`:** a struct of 0x68 bytes, as two landed headers declare it ahead. Members with their types and `const` from FableWin.pdb and Ego_r.pdb, which agree; the offsets are those that 0x00BF9BC0 writes and 0x00B991D0 reads.
- **`/d2inlS127` for 0x00BF9BC0** (`CATALOG_EDITS.tsv`; `// Flags:` and `// Inline-budget:` in the source). The constructor of the struct is written in the class, without a keyword: FableWin.pdb has it in `engine_primitive_manager_repeated_meshes.hpp` line 51. Fable.exe has it only expanded, in 0x00BF9BC0. At the default limit VC7.1 calls it, and the row has 128 bytes instead of 254.
  - 127 is the smallest N that is equal: 126 gives 128 bytes, 127 gives 254. `/d2inlT` needs 132.
  - With the flag the function and every copy it uses are equal to Fable.exe, so it changes no other expansion.
  - The objects of 0x00BF9CC0 and 0x00BFABA0 reach the header too and have no copy of the constructor.
- **New header `GFRelocateData.h`** with the templates `GFRelocateData` and `GFDataIsInsideBlock`; FableWin.pdb has them in `lib_handle_based_memory_pool.hpp` 247-252 and 256-266. 0x00BFB750, the copy of the second one for `C4DVector*`, takes its template from there instead of from its own file.
- **The arguments of that constructor:** the wind factor of the type is the eighth and the object scale the eleventh, as the debug build passes them. The landed 0x00BF9BC0 had them the other way round; their product, the only place where both meet, is the same.
- **`/d2inlS100` for 0x00BFABA0** (`CATALOG_EDITS.tsv`; `// Flags:` and `// Inline-budget:` in the source). Fable.exe has the assignment of `CEnginePrimitiveHandle` expanded in this function, at 0x00BFABC8 to 0x00BFAC1A. At the default limit VC7.1 calls it, and the row has 124 bytes instead of 205. The landed row had a keyword on its local handle; no keyword is needed now.
  - 100 is the smallest N that is equal: 99 gives 124 bytes, 100 gives 205. `/d2inlT` needs 105.
  - Tried: every N from 1 to 200 and every tenth from 210 to 800, for both flags. Every value from the smallest on is equal, every value below it is not. 0x00BF9BC0, read the same way, is unequal at `/d2inlS126` and `/d2inlT131` and equal at `/d2inlS127` and `/d2inlT132`.
  - All 14 functions of the object are the same as with the existing switch `FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_ASSIGN_FORCEINLINE`, so the flag changes no other expansion.
- **Three changed headers, each by a switch that is off by default:**
  - `CLocalDetailPrimitiveRepeatedMesh.h`, `FABLE_RETAIL_CLOCALDETAILPRIMITIVEREPEATEDMESH_SETUPPRIMITIVEDESC`: the private `SetupPrimitiveDesc`.
  - `CLocalDetailPrimitiveMeshZSpriteBatch.h`, `FABLE_RETAIL_CLOCALDETAILOBJECTCOLLECTIONTYPE_WIND`: `HasLandscapeNormalLighting` and `PeekWindSkewRandomFactor` of `CLocalDetailObjectCollectionType`.
  - `CEngineInternalPrimitiveRepeatedStaticMesh.h`, `FABLE_RETAIL_CENGINEINTERNALPRIMITIVEREPEATEDSTATICMESH_CONST_MEMBERS`: four members point to `const`, as in FableWin.pdb.
- **No home changes between strong and pick-any.** FableWin.pdb gives the six member functions source lines in `.cpp` files (`srclines.py`): `engine_local_detail_primitives.cpp` 131-146 (0x00BF9BC0), 151-154 (0x00BFABA0), 170-203 (0x00BF9CC0); `engine_primitive_manager_repeated_meshes.cpp` 88-93 (0x00B98DA0), 172-184 (0x00B9AB30), 190-214 (0x00B991D0).
- **`// Leaf:` and `// Flags:` lines written by the build:** none; the `// Flags:` lines of 0x00BF9BC0 and 0x00BFABA0 are in the rows' own sources.
- **0x00B9C710 comes along:** it only includes the file of 0x00B9AB30. Its text does not change, and it is equal.
- **Four binding lines go, two come (`TABLE_CHANGES.tsv`):** the old spellings of 0x00B32F70, 0x00B31FE0, 0x00BF9BC0 and 0x00BFB750 are no longer named by any row. Four moves of the tracker are expected, all to `agree_pdb` (`EXPECTED_MOVES.tsv`).

## 1. What changes, and why

**Problem.** The rows had 37 local classes between them: the renderer, the handle, the counted pointer, the primitive, the bounding volumes and the description, some with invented functions.

**Change.** They use the shared headers. 0x00B98DA0 reads the member at +0x88 of the renderer as `RepeatedMeshDrawDistanceFactor` through its getter in `CEnginePrimitiveRendererSharedData.h`, and 0x00B991D0 the one at +0x04 as `BlockOnLoad`; both were fields of an invented record.

The two templates `GFDataIsInsideBlock` and `GFRelocateData` stand in `engine/GFRelocateData.h`, once for 0x00BF9CC0 and 0x00BFB750. Of the copies in the object of 0x00BF9CC0 only `GFDataIsInsideBlock<C4DVector*>` is called, as in Fable.exe; it is equal to its home 0x00BFB750.

## 2. Evidence

- All seven rows and 0x00B9C710 are equal to Fable.exe.
- Slots and lengths were read from Fable.exe by the builder's table check and by gate step 6 on the finished objects: 8 OK.
- Access letters (`access_def.py`): 8 of 8 objects, no name with another letter.
- Copies: every function that the objects reach was compared with Fable.exe by the addresses in its own code: 10 functions, none differs.
- Header readers with the switches off, sources and tests: 29 rows can reach one of the three changed headers by their source or their test. The text after the preprocessor is the same before and after for all of them. They were not compiled.
- Checks before the gate, with the kit applied at 929e2b3ab5: pre-check PASS; step 4: 8 of 8 rows; step 4c: 29 references, 0 BAD; step 4d: 8 rows, 0 differ; step 6b: exit code 0, 0 clashes; step 7b (link of the owners' new objects): 0 symbols defined twice that HEAD does not have.
- Behaviour tests, `logs/kit_tests.log`: 8 rows, 0 not PASS. Each of the seven changed rows has a new test that links the row's own object. The old ones tested a model and not the row.
  - 16 deliberate errors, each in a copy of a row: all 16 tests failed.
  - All tests were run once more with every freed block filled with 0xDD: all pass.
  - The callees are stand-ins, so the tests say nothing about them.

## 3. Not checked

- 0x00B9AB30 and 0x00BFABA0 call `~CBaseClass` by that name, as at HEAD, where its binding has an open conflict (`reloc_audit.tsv`). The kit does not touch it.
- The order of functions in a linked image.

## Used copies that call a name without a home (NONAME, `usedcopies.py`)

None in the rows of this kit.

## Copies that differ from their landed function at HEAD already

None in the rows of this kit.

## Landing
- Queue subject: `land: repeated meshes of the local details on the shared headers, with the class of their description (C_LOCALDETAIL_1)`
- Body: `Six functions had local models of the renderer, the primitive handle and the mesh description, and a template stood in two files. They use the shared headers now, two of them new. 0x00BF9BC0 gets its real name, SetupPrimitiveDesc. No row's own function changes a byte.`
