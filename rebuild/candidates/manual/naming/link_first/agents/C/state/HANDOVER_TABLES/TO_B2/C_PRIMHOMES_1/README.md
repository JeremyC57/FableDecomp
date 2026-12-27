# C_PRIMHOMES_1: the primitive handle's inline functions get one home, and the functions that add and update repeated primitives stand on the engine's classes

Account C kit (builder CB2), 28 rows, 9 shared headers. Built from B's hand-over (draft B_PRIMHOMES_1, 19 rows), with nine rows more. Built with `respell_batch.py prep / build` (names in `logs/HAND.tsv`, edits in `logs/edits.patch`). Built at BASEHASH. It comes after C_RES_2 (both edit engine/CLocalDetailPrimitiveMeshZSpriteBatch.h) and after C_IPRIM_3 (both edit engine/CEngineInternalPrimitiveBase.h).

**What differs from B's draft.**
- 0x00B94D30, 0x00BACDD0, 0x00BABA70, 0x00B32FF0, 0x00B98D50, 0x00B98DA0, 0x00B98DE0, 0x00B99BB0 and 0x00B9C710 are new in the kit.
- 0x00B9AB30 and 0x00B32F70 have no class of their own any more. B's draft kept the primitive's classes in 0x00B9AB30, with casts between them and the shared ones.
- The engine/CEnginePrimitiveRenderer.h opt-in declares AddRepeatedZSprite too.
- Every row was compiled, compared and tested again on the newest text.

## 1. What changes, and why

**CEnginePrimitiveHandle.** 0x0041BE50 (constructor) and 0x0041C4A0 (destructor) were strong definitions of classes written in the rows. In retail both are inline members; nothing calls the two addresses, and the linker kept one copy.
- 0x0041BE50 builds one handle from engine/CEnginePrimitiveHandle.h. The compiler then emits the constructor, Clear, the destructor and the deleting destructor, each equal to retail. 0x0041C4A0 is a thin row of that file.
- 0x005BB9E4 stood under the same constructor name as 0x0041BE50, and 0x005BB32E under `CEnginePrimitiveHandle(long)`, which is in no PDB. They are STLport's `__default_constructed<CEnginePrimitiveHandle>` and `__default_constructed_aux`, as the landed pair 0x00A60860 and 0x00A606C0 for another type. Both are instantiated from stlport/fable_map.h with `/O2 /Oy /W3 /Gr /Os` (`CATALOG_EDITS.tsv`): they are `__fastcall` and size code.

**AddPrimitive.** Two functions of this name stood under wrong names or signatures.

| Address | Name now (both PDBs) | At HEAD |
|---|---|---|
| 0x00B94D30 | `?AddPrimitive@CEngineScene@@QAEXAAVCEngineInternalPrimitiveBase@@K@Z` | with a pointer; the row wrote the scene, the map and the primitive itself |
| 0x00BACDD0 | `?AddPrimitive@CEnginePrimitiveManager@@QAEXAAVCEngineInternalPrimitiveBase@@K@Z` | the constructor of a pair of a map; six landed rows already call the address by the right name |

0x00B94D30 has two callers in Fable.exe, 0x00B9AB30 and 0x00BACDD0; both are in the kit. 0x00BACDD0 has seven; the seventh, 0x00BABA70, called it `RegisterPrimitive(..., bool)` and is in the kit. 0x00B94D30 calls CEngineSceneMap::AddPrimitive 0x00B93B30 by the name of its landed row (private, a reference).

**Repeated meshes and z sprites.** The renderer forwards to a manager, and the manager makes the primitive.

| Address | Name now (both PDBs) |
|---|---|
| 0x00B31FE0, 0x00B991D0 | UpdateRepeatedStaticMesh of CEnginePrimitiveRenderer and of CEnginePrimitiveManagerRepeatedStaticMeshes |
| 0x00B32F70, 0x00B9AB30 | AddRepeatedStaticMesh of the same two classes |
| 0x00B32FF0, 0x00BABA70 | AddRepeatedZSprite of CEnginePrimitiveRenderer and of CEnginePrimitiveManagerRepeatedZSprites |
| 0x00BF9BC0 | `CLocalDetailPrimitiveRepeatedMesh::SetupPrimitiveDesc` (private) |

0x00B32FF0 was landed as a script predicate, a label that the catalog had copied from an equal body. It reads the member +0x298, which is RepeatedZSpriteManager of the renderer. 0x00BF9CC0 and 0x00BFABA0 call these functions by their names.

**The class CEngineInternalPrimitiveRepeatedStaticMesh.** engine/CEngineInternalPrimitiveRepeatedStaticMesh.h gets its virtual functions as in retail's table 0x012A3F4C: slot 2 CollectStats 0x00B98DE0, 13 GetFadeDistance 0x00B98DA0, 16 GetBoundingBoxTransform 0x00B98D50, 17 GetBoundingBoxWorldSpace 0x00B98D70, 20 IsInsideFrustum 0x00B99BB0. The four rows are methods of it now; at HEAD they were free functions or methods of private classes. The destructor is implicit (compgen=1 in both PDBs). 0x00B9AB30 expands the constructor (one PDB, FableWin) and so emits the full table; the deleting destructor 0x00B9C710 is a thin row of it.

**Local detail primitives.**
- 0x00BDF6D0 is `CLocalDetailPrimitiveBase::RenderUpdate` on the shared header (FableWin; the landed override 0x00BFAD90 has the same signature).
- The constructors 0x00BDFB50, 0x00BFAA80 and 0x00BFAC70 list the ten virtual functions of their tables, take CMovableResource and the handle from the shared headers and declare the class's own `operator delete`. So their tables 0x012A7DB0, 0x012A7E04, 0x012A82AC and 0x012A82D8 name retail's functions.
- The deleting destructors 0x00BDF720, 0x00BDFD60 and 0x00BFBC50 are thin rows of these constructors. 0x00BFAAE0 declares the class's `operator delete` too, so its copy of 0x00BFBC50 equals the home.

**Shared headers.** All additions are off by default. No size or offset changes.

| Header | Opt-in |
|---|---|
| engine/CEngineScene.h | `..._ADDPRIMITIVE`; `..._UPDATESTATS`, the type of UpdateStats with the PDB's three counters |
| engine/CEngineSceneMap.h | `..._ADDPRIMITIVE_CALL`: the private AddPrimitive, CEngineScene as friend |
| engine/CEngineInternalPrimitiveBase.h | `..._SCENE_ADDPRIMITIVE`: GetEnable, GetRenderLayerMask, AddToList |
| engine/CEngineInternalPrimitiveRepeatedStaticMesh.h | `FABLE_RETAIL_VT_...` (the virtual functions), `..._CTOR` |
| engine/CEnginePrimitiveManagerRepeatedStaticMeshes.h | `..._REPEATEDMESH_DECLS`: AddRepeatedStaticMesh, UpdateRepeatedStaticMesh |
| engine/CEnginePrimitiveManagerRepeatedZSprites.h | `..._ADDREPEATEDZSPRITE`: AddRepeatedZSprite, UpdateRepeatedZSprite, on the class with the virtual functions |
| engine/CEnginePrimitiveRenderer.h | `..._ADDREPEATED`: AddRepeatedStaticMesh, AddRepeatedZSprite |
| engine/CLocalDetailPrimitiveRepeatedMesh.h | `..._SETUPPRIMITIVEDESC` |
| engine/CLocalDetailPrimitiveMeshZSpriteBatch.h | `FABLE_RETAIL_CLOCALDETAILOBJECTCOLLECTIONTYPE_NORMAL_AND_WIND`: two getters |

INCL

**Homes that turn pick-any.** HOMES

**Keywords.** 0x00B99BB0 keeps the two FORCEINLINE functions that it had (CalcShortestDistanceToPoint and ...Squared of C3DBoundingBox, now members of the shared class). Plain inline gives other code: the squared distance is called, 203 bytes against 475. KEYWORDS

**Changed comments.** The header comments of 0x00B94D30, 0x00BACDD0, 0x00BABA70, 0x00B32FF0, 0x00B32F70, 0x00B98D50, 0x00B98DA0, 0x00B98DE0, 0x00B99BB0 and 0x00B9C710 are new. `// Leaf:` follows the names of the kit. The `// Retail-asm:` lines of 0x00B99BB0 are unchanged. The catalog's Module of four rows is corrected (`CATALOG_EDITS.tsv`).

**Class tables.** VTAB

## 2. Evidence

- Each row was compiled at HEAD and with the kit. The row's own function is byte-equal in all 28.
- **Copies that differ from retail.** HEADNEQ
- **Outside copies.** OUTSIDE
- Names against the PDBs' signatures (`pdb_sig_check.py`): SIGS
- Local classes (`local_models.py`): LOCAL

**Still open.** 0x00B9AB30 keeps a private description class (CAddMeshDesc, only the field Persistent +0x58), as seven other rows do. OPEN

## 3. Checks

- Build: BUILT. Behaviour tests: `logs/kit_tests.log`. The tests of 0x0041BE50, 0x0041C4A0, 0x005BB32E and 0x005BB9E4 check the shared functions now. The tests of 0x00B32FF0 and 0x00B98DE0 are written new for the rows' real signatures; they check the same as before: the target object, the arguments and the number of calls. No other test changes.
- Pre-check with LAND_PRE=1 (`logs/precheck.log`), call targets and row data against Fable.exe: passed. Full gate: `logs/land_check.log`.

## Landing

- Queue subject: land: the primitive handle's constructor and destructor have one home, and repeated meshes and z sprites are added under retail's names
- Body: 28 rows. The handle's inline functions come from one file on the shared header. CEngineScene::AddPrimitive and CEnginePrimitiveManager::AddPrimitive take their PDB names, and all their callers use them. The repeated static mesh primitive has its virtual functions in the shared header, so the tables in the objects name retail's functions. Add-only opt-ins in nine headers.
