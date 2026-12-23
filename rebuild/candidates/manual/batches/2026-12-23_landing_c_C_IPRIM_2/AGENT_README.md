# C_IPRIM_2: virtual functions of the internal mesh primitives are members of their classes

Account C kit (builder CB2), from plan C5, group IPRIM, second part: 22 rows, 2 shared headers, 21 names. Built with `respell_batch.py prep / build` (names in `logs/HAND.tsv`, edits in `logs/edits.patch`). Built at fc2db92336. It builds on C_IPRIM_1, which has landed.

## 1. What changes, and why

**Problem.** These functions stand in the class tables of the internal mesh primitives, but their rows defined them as free functions or as methods of made-up classes. A table that names retail's function then had nothing to point at.

**Edit.** Each function is a member of its class now, from the shared header that C_IPRIM_1 completed, with the PDBs' signature and access. The row-local classes for these primitives are gone.

**Names.** All 21 are in Ego_r and FableWin. Each function that is virtual stands in the named slot of the class's table.

| Row | Name now |
|---|---|
| 0x00B9D060 | CEngineInternalPrimitive2DStaticMesh::IsInsideFrustum |
| 0x00B9D090 | CEngineInternalPrimitive2DStaticMesh::SetObjectTransform |
| 0x00B9D0B0 | CEngineInternalPrimitive2DStaticMesh::GetTransformFrameStart |
| 0x00B9D0D0 | CEngineInternalPrimitive2DStaticMesh::GetTransformFrameEnd |
| 0x00B9E290 | CEngineInternalPrimitive2DStaticMesh::GetBoundingBoxTransform |
| 0x00B9D0F0 | CEngineInternalPrimitiveStaticMeshFromFile::Update |
| 0x00B9E570 | CEngineInternalPrimitiveMorphedStaticMesh::Update |
| 0x00BAA410 | CEngineInternalPrimitiveRepeatedZSprite::GetBoundingBoxTransform |
| 0x00BACBA0 | CEngineInternalPrimitiveOcclusionGroup::GetBoundingBoxWorldSpace |
| 0x00BC5FB0 | CEngineInternalPrimitiveGroup::GetAsOcclusionPrimitive |
| 0x00BC5FF0 | CEngineInternalPrimitiveGroup::GetBoundingBoxWorldSpace |
| 0x00BCEA10 | CEngineInternalPrimitiveAnimatedMesh::GetTransformFrameEnd |
| 0x00BCEA30 | CEngineInternalPrimitive2DAnimatedMesh::GetRenderLayerMask |
| 0x00BCEA40 | CEngineInternalPrimitive2DAnimatedMesh::IsInsideFrustum |
| 0x00BCF760 | CEngineInternalPrimitive2DAnimatedMesh::GetTransformFrameStart |
| 0x00BCF930 | CEngineInternalPrimitive2DAnimatedMesh::GetTransformFrameEnd |
| 0x00BCFDE0 | CEngineInternalPrimitive2DAnimatedMesh::InitialiseSimulation |
| 0x00BCEA50 | CEngineInternalPrimitiveAnimatedMeshFromFile::Update |
| 0x00BD2B70 | CEngineInternalPrimitiveMorphedAnimatedMesh::Update |
| 0x00BD2D50 | CEngineInternalPrimitive2DMorphedAnimatedMesh::Update |
| 0x00BEBE90 | CEngineInternalPrimitiveMorphInfo::SetHiddenMaterials (not virtual) |

**0x00BEBE90 and its callers.** SetHiddenMaterials is called by the three Update functions 0x00B9E570, 0x00BD2B70 and 0x00BD2D50. Each called it by a made-up name; home and all three callers change here. The catalog and the function manifest called the address Assign of the module CKeyedBuffer_00bebe90; CATALOG_EDITS.tsv, LABELS.tsv and MANIFEST_RELABEL.tsv correct that.

**0x00BE25F0 (deleting destructor of the 2D viewport primitive)** becomes a thin row of 0x00BE21F0. It had a class of its own, and its object held and used a copy of the constructor 0x00BE21F0 with 24 bytes for 105. That is the one differing copy that C_IPRIM_1 left. The copy is retail's now. The row keeps its name and its bytes.

**Shared headers.** All additions are off by default.

- engine/C3DBoundingBox.h: ExpandToUnion. The name is in one PDB (FableWin); retail has the function inline in 0x00BC5FF0. It is a plain member; the row sets a flag for it, see below.
- engine/CEngineInternalPrimitiveMorphInfo.h: declarations of SetHiddenMaterials and, for the next kit C_IPRIM_3, of the default constructor 0x00BAA250. No row of this kit switches the second one on.

**An inline flag for 0x00BC5FF0.** Plain C++ alone does not give retail's code: VC7.1 calls ExpandToUnion, and the function has 136 bytes for 266. With `/d2inlT119` it expands the function, and all 266 bytes are retail's. 119 is the smallest number that works: 60, 80, 100, 114, 115, 116 and 118 do not; 120, 130, 150, 170, 185, 200 and 400 do. `/d2inlS<N>` works from about 105 on (101 does not). The other nine functions of the object have the same bytes with and without the flag. The flag is the second choice of the owner's order of 2026-11-08; the third, a keyword in the shared header, is not needed. It is in the catalog (CATALOG_EDITS.tsv), and the row has the `// Flags:` and `// Inline-budget:` lines. For the build the catalog line was one local commit, which was dropped afterwards; pre-check and gate run on plain FullDecomp.

**Method pointers that are gone.** 0x00BC5FF0 and 0x00BCFDE0 called virtual functions through method pointers that they read from the class table. They are plain virtual calls now.

**Local classes that stay.** 0x00BACBA0 keeps its own CEngineSceneGrid with one method, and 0x00BCFDE0 keeps its simulation classes, as its landed twin 0x00BCFCB0. 0x00BCF760 and 0x00BCF930 each keep their small CMatrix3x3 and its Rotate helper; both are HEAD's text, unchanged by this kit. 0x00BCFDE0 also still reads the simulation pointer at +0x64 through a reinterpret_cast, as it did before. The shared class has the member there, CIVCountedPointer<CEnginePrimitiveSimulationInfo> SimulationInfo (engine/CEngineInternalPrimitiveMeshBase.h). The row cannot use it alone: CEnginePrimitiveSimulationInfo is one of its own classes, with stand-in types for the counted pointer and the array, and three of its callees (0x00BA7CF0, 0x00B82330, 0x00B817D0) are called by names made from these types. The shared classes, the member and the three names come together with 0x00BCFCB0 in a later kit.

## 2. Evidence

- Each row was compiled at HEAD and with the kit. The row's own function is byte-equal in all 22.
- One object holds class tables, the one of 0x00BE25F0. They were compared slot by slot with Fable.exe (`vtgate2.py`) and pass, as they did before.
- Every new or changed copy of a function that has a landed row was compared with Fable.exe. One differs, see the next point.

**One kept copy (PK_DEBT.tsv).** The object of 0x00BEBE90 gains a copy of `?erase@?$vector@EV?$allocator@E@std@@@std@@QAEPAEPAE0@Z`. Nothing uses it: only its own debug section refers to it. It is identical to the copy that the landed row 0x004A21F0 emits (`logs/COMDAT_CMP_00bebe90_vector_uchar_erase.txt`). It differs from retail's 0x00485B18, because that function comes from an object that was built for size, and this one for speed. Two other forms were tried: the header's other set and vector forms give 34 bytes and still differ, and the POD form of the vector does not compile here. With this row, 20 objects hold the copy; 19 did before.

**Copies that differ from retail before and after.** None: apart from the copy above, no object of the 22 rows holds a copy that differs from its landed row. The gate log's line "owners' NEQ copies their HEAD objects also have, unchanged: 1" counts that same kept copy a second time: it is the only NEQ line in the comparison files of the 22 rows, and HEAD's object of 0x00BEBE90 does not have it.

**Outside copies.** The gate's step 6b compares every landed object outside the kit that defines one of the 21 new names. There is none.

## 3. Checks

- Build: 22 rows proven, 0 lines left. Behaviour tests: 22 PASS (`logs/kit_tests.log`). The tests of 0x00B9D090, 0x00B9D0B0 and 0x00BACBA0 called the functions by their old names; they call the members now and check the same.
- Pre-check with LAND_PRE=1 (`logs/precheck.log`): passed.
- Full gate: `logs/land_check.log`.

**Changed `// Leaf:` comments.** They follow the names of the kit. Another spelling: 0x00B9D060, 0x00B9D0B0, 0x00B9D0D0, 0x00B9D0F0, 0x00B9E290, 0x00BAA410, 0x00BACBA0, 0x00BC5FF0, 0x00BCEA10, 0x00BCEA40, 0x00BCF760, 0x00BCF930, 0x00BCFDE0. A new line: 0x00B9D090, 0x00B9E570, 0x00BC5FB0, 0x00BCEA30, 0x00BCEA50, 0x00BD2B70, 0x00BD2D50, 0x00BEBE90. Changed `// Flags:` lines: 0x00BC5FF0.

## Landing

- Queue subject: land: virtual functions of the internal mesh primitives are members of their classes
- Body: 21 functions of the internal mesh primitives were free functions or methods of made-up classes. They are members of the shared classes now, with the names of both PDBs, and the callers of SetHiddenMaterials use its name. 0x00BE25F0 becomes a thin row, which removes a wrong copy of the viewport primitive's constructor. The additions to two shared headers are off by default.
