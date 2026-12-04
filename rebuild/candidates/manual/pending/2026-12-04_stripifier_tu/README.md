# Stripifier translation unit (2026-12-04, account A)

The owner chose to land the stripifier rows as include-only rows of the one original compiland
(`rebuild/src/compiled/00/f3/CTriangleStripifier2_FindBestStartVertex_00f3e120.cpp`, Codex next-50 rank 7) instead of
duplicate bodies. Every row below was graded strict (LANDVERIFY_STRICT_HEADERS / LEAF / RELOCS) on the final tree.

| address | row | before | after |
| --- | --- | --- | --- |
| 0x00F3B970 | StripUnusedVerts | RELOCATION_MATCH | include-only, RELOCATION_MATCH |
| 0x00F3BA70 | BuildCacheOptimizedVertexList | RELOCATION_MATCH | include-only, RELOCATION_MATCH |
| 0x00F3CF50 | CalcSectionPolyMask | RELOCATION_MATCH | include-only, RELOCATION_MATCH |
| 0x00F3D200 | CheckForReshadedVerts | RELOCATION_MATCH | include-only, RELOCATION_MATCH |
| 0x00F3D830 | CalcSectionScore | HEADER_POLICY | include-only, RELOCATION_MATCH |
| 0x00F3F3A0 | GenerateTriangleListAndStrip (triangles) | HEADER_POLICY | include-only, RELOCATION_MATCH |
| 0x00F3F5A0 | ReorderTriangleListInPlace | HEADER_POLICY | include-only, RELOCATION_MATCH |
| 0x00F3F890 | vector<CArray<unsigned short> >::_M_insert_overflow | HEADER_POLICY | include-only, RELOCATION_MATCH |
| 0x00F3F820 | vector<CArray<unsigned short> >::_M_clear | RELOCATION_MATCH as stand-in `Destroy_CRetailVector_00f3f820` | include-only under the real name, new test, RELOCATION_MATCH |
| 0x00F3D980 | BuildRings | unlanded, DIFFER(2301v1947) | **new landing**, include-only, RELOCATION_MATCH |
| 0x00F3BDD0 | FillInTriStrip | RELOCATION_MATCH | kept separate |
| 0x00F3D320 | GetMeshIslandSubsection | RELOCATION_MATCH | kept separate |
| 0x00F3E6B0 | BuildVertexAndPolyMaps | RELOCATION_MATCH | kept separate |
| 0x00F3EA50 | GenerateTriangleListAndStrip (index list) | unlanded, DIFFER(2603v2379) | still unlanded, DIFFER(2379v2379); source and fixture here |

Notes:
- Every include-only row takes the compiland's flags `/O2 /Oy /W3 /Gr /d2inlT70`, and its leaf line is the full decorated
  name: the compiland defines both GenerateTriangleListAndStrip overloads, so the short leaf picked the wrong one.
- The three rows kept separate grade DIFFER when compiled from the compiland under either flag set. FillInTriStrip and
  GetMeshIslandSubsection have different bodies there. BuildVertexAndPolyMaps has the same body text but needs its own
  STLport header switches. Moving the landed bodies and switches into the compiland was tried: it broke 0x00F3E120 and
  0x00F3D200 (LINK_FAIL) and 0x00F3D830 (RELOC_IDENTITY), and the three still differed. So it was reverted, after two tries.
- New bindings: `?push_back@?$CArray@G@@QAEXABG@Z` -> 0x009B4A20 (Ego_r name; same code as vector<unsigned short>::push_back)
  for BuildRings, and the real `vector<C3DTriangle2>::_M_fill_insert` name for 0x00F3F3A0. Five placeholder-typed bindings
  of 0x00F3F3A0 / 0x00F3F5A0 (`CIndexArray`, `CTriangleArray`, `CopyTriangles`, `GenerateStrips`) were removed.
- The old 0x00F3F3A0 and 0x00F3F5A0 tests compile their own copy of the function, not the landed object. They still pass,
  but they test the copy. That predates this change and is left as a follow-up.
- Outside caller 0x00B6EDF0 (binds 0x00F3EA50) still grades RELOCATION_MATCH strict.
