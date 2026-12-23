# B_PRIMHOMES_1: 19 rows, the primitive handle's inline functions in one unit, two STLport helpers named, and the local detail primitives and repeated meshes on shared names

Account B link-first kit (B6), from sheet PRIMITIVEHANDLE_DTOR, the rows left out of B_DELDTOR_4, and the repeated mesh rows of B7. Built at __BASE__. Gated at __GATED__. Add-only opt-ins in four headers.

**Problem.**
- 0x0041BE50 and 0x0041C4A0, the constructor and destructor of CEnginePrimitiveHandle, were strong definitions of row-local models. In retail both are inline members that nothing calls: the linker kept one copy.
- 0x005BB9E4 stood under the same constructor name as 0x0041BE50, and 0x005BB32E under `CEnginePrimitiveHandle(long)`. That name was never in a PDB.
- Four class tables of the local detail primitives (0x012A7DB0, 0x012A7E04, 0x012A82AC, 0x012A82D8) had wrong or made-up names in slots 0 and 4, and their constructors emitted short tables and unequal copies of the deleting destructors.
- The functions that add and update repeated static meshes stood under stand-in names with private handle and description classes.

**Fix.**
- **0x0041BE50** builds one handle from engine/CEnginePrimitiveHandle.h. VC7.1 then emits the constructor, Clear, the destructor and the deleting destructor, each equal to its retail body. **0x0041C4A0** is a thin row of that unit.
- **0x005BB9E4** and **0x005BB32E** are explicit instantiations of STLport's `__default_constructed<CEnginePrimitiveHandle>` and `__default_constructed_aux` from stlport/fable_map.h. Their catalog flags become `/O2 /Oy /W3 /Gr /Os`: the functions are __fastcall and size code.
- **0x00BDF6D0** is `CLocalDetailPrimitiveBase::RenderUpdate` on the shared header.
- **Constructors 0x00BDFB50, 0x00BFAA80 and 0x00BFAC70.** Their classes list the ten virtual functions of the tables, take CMovableResource and the handle from the shared headers, and declare the class's own `operator delete`.
- **Deleting destructors 0x00BDF720, 0x00BDFD60 and 0x00BFBC50** are thin rows of the constructors, which emit them beside the class table (OPTION_S.tsv).
- **0x00BFAAE0** (~CLocalDetailPrimitiveRepeatedMesh) declares the class's `operator delete` too, so its copy of 0x00BFBC50 equals the home.
- **Repeated meshes.** 0x00B31FE0, 0x00B32F70, 0x00B991D0, 0x00B9AB30 and 0x00BF9BC0 take their PDB names, and 0x00BF9CC0 and 0x00BFABA0 call them by these names. 0x00B9AB30 uses the shared handle, so it calls CEngineScene::AddPrimitive 0x00B94D30 by the name of its landed row. 0x00BF9CC0 also calls `GFDataIsInsideBlock<C4DVector*>` 0x00BFB750 by the name of its landed row.

**Names.**
- 0x005BB9E4 and 0x005BB32E: STLport 4.6 type_traits.h, as the landed pair 0x00A60860 and 0x00A606C0 of map<.., CChecksumCacheFile::CEntry>. Both are COMDATs of the CTCInventoryClothing object, beside `map<long, CEnginePrimitiveHandle>::operator[]` 0x005BBFD6, which expands them.
  The unread argument of 0x005BB32E is STLport's `__false_type` tag.
  No table line and no other row binds `??0CEnginePrimitiveHandle@@QAE@XZ` at 0x005BB9E4 or `??0CEnginePrimitiveHandle@@QAE@J@Z` at 0x005BB32E; only the rows' own `// Leaf:` lines had them.
- 0x00B31FE0, 0x00B32F70, 0x00B991D0, 0x00B9AB30 and 0x00BF9BC0 (private): Ego_r.pdb and FableWin.pdb.
- 0x00BDF6D0: FableWin.pdb; the landed override 0x00BFAD90 has the same signature.
- 0x00BDF720 and 0x00BDFD60: slot 0 of 0x012A7DB0 and 0x012A7E04; FableWin.pdb has both.

**Home changes.** Strong to pick-any, bytes unchanged. Homes: 0x0041BE50, 0x0041C4A0 and 0x00BDFD60.
- Every landed row that defines one of the kit's names was compiled and compared with its home (`logs/OUTDIFF.txt`). All copies outside the kit are identical.
- The 48 rows whose copy of 0x0041C4A0 differed were cured first: B_PRIMHANDLE_3 (22), B_PRIMHANDLE_4 (19), B_MOVIE_1 (3) and B_VTCURES_1 (4).

**Headers.** All opt-ins are declarations or inline getters, off by default, with no layout change:
- engine/CEnginePrimitiveManagerRepeatedStaticMeshes.h: `..._REPEATEDMESH_DECLS` (AddRepeatedStaticMesh, UpdateRepeatedStaticMesh).
- engine/CEnginePrimitiveRenderer.h: `FABLE_RETAIL_CENGINEPRIMITIVERENDERER_ADDREPEATEDSTATICMESH`.
- engine/CLocalDetailPrimitiveRepeatedMesh.h: `..._SETUPPRIMITIVEDESC`. engine/CLocalDetailPrimitiveMeshZSpriteBatch.h: `FABLE_RETAIL_CLOCALDETAILOBJECTCOLLECTIONTYPE_NORMAL_AND_WIND` (two getters).
- In the last two, four size asserts take the fixed line form (FABLE_STATIC_ASSERT_AT), so that includers do not change.

**Class tables.** 0x00B9AB30 emitted the handle's table under the private name `??_7CEnginePrimitiveHandleNative@@6B@`. It emits `??_7CEnginePrimitiveHandle@@6B@` now, and VT_GONE.tsv names 0x0041C500 as an emitter.

**Tests.** 0x0041BE50, 0x0041C4A0, 0x005BB9E4 and 0x005BB32E get tests of the shared functions. The others are unchanged.

**Proof.** Every row grades MATCH or RELOCATION_MATCH, and its graded function equals HEAD's under the respelt names (LEAFEQ.tsv).

**Copies.** No differing pick-any copy is left in the kit rows.

**Local models.** The kit adds none. These rows keep local classes that have a shared header, as at HEAD (fewer than at HEAD in 0x00BDFB50, 0x00BF9BC0, 0x00BFAA80, 0x00BFAC70): 0x00B32F70 (CEnginePrimitiveHandle, CEnginePrimitiveManagerRepeatedStaticMeshes, CEnginePrimitiveRenderer); 0x00B991D0 (C3DBoundingBox, C3DBoundingSphere, C4DVector, CEngineFadeDistance, CEnginePrimitiveHandle); 0x00B9AB30 (C3DBoundingBox, C3DBoundingSphere, CEngineScene); 0x00BDFB50 (C3DBoundingBox, C3DBoundingSphere, CMatrix3x4); 0x00BF9BC0 (CEngineFadeDistance); 0x00BF9CC0, 0x00BFABA0 (C4DVector, CEnginePersistentPrimitiveBase, CEnginePrimitiveHandle, CIVCountedPointeeBase, CLocalDetailPrimitiveMeshZSpriteBatch, CLocalDetailPrimitiveRepeatedMesh, CMovableResource); 0x00BFAA80 (C3DBoundingBox, C3DBoundingSphere, CLocalDetailPrimitiveRepeatedMesh, CMatrix3x4); 0x00BFAAE0 (C4DVector, CEngineLandscapeMemoryManager, CEnginePersistentPrimitiveBase, CEnginePrimitiveHandle, CIVCountedPointeeBase, CLocalDetailPrimitiveMeshZSpriteBatch, CLocalDetailPrimitiveRepeatedMesh, CMovableResource); 0x00BFAC70 (C3DBoundingBox, C3DBoundingSphere, CLocalDetailPrimitiveMeshZSpriteBatch).

**Debt.** None.

**Census.** The residual-text census was run for rows without a cache entry at HEAD: @C@.

**Left.**
- Slot 3 of the four tables, CMovableResource::Verify 0x009D5100, has the right name; account A holds the row.
- 0x00A2F190, 0x00B8DA80, 0x00BB99A0, 0x00BC2280, 0x00BF73A0 and 0x00BF8D10 put `v00` into slot 0 of CMovableResource's table.
- 0x00B9AB30 names the table 0x012A3F4C by a stand-in class, CEngineInternalRepeatedStaticMeshNative, and calls the base constructor 0x00B8FF00 by one, as at HEAD: the overrides of CEngineInternalPrimitiveRepeatedStaticMesh (0x00B98D50, 0x00B98DE0, 0x00B99BB0, 0x00B9C650, 0x00B9C710) have to take their names first.

**Moves.** EXPECTED_MOVES.tsv (@M@).

## Landing
- Queue subject: `land: 19 rows, CEnginePrimitiveHandle's constructor and destructor become inline copies like retail's, and the local detail primitives name every table slot, @M@ tracker moves`
- Body: `Link-first (account B, B6, kit B_PRIMHOMES_1): the handle's inline functions come from one unit with the shared header, two STLport helpers leave the constructor's name, the local detail primitives emit their full class tables, and the repeated mesh functions take their PDB names. Leaves unchanged; add-only opt-ins in four headers. Built at __BASE__.`
