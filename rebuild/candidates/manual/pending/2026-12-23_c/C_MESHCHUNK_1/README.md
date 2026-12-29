# C_MESHCHUNK_1: the finders of the mesh, material and animation chunks in one file with their callers, 17 rows

Account C link-first kit, from A's table of the double definitions. No function changes: every row's own bytes are Fable.exe's before and after.

**On top: what needs reading**

- **Two homes go from pick-any to strong**: 0x00AC0E50 and 0x00AC0EE0, each with a line in TO_STRONG.tsv.
- **Seven names with a double definition are cured**: lines 375, 376, 377, 378, 381, 382 and 383 of A's table (DOUBLE_DEFS_2026-12-23.tsv). Line 425, PeekVertices, was cured on 23 December already; caller and finder stand in one file now all the same.
- **Four rows come from C_WCURE_13** of the combined order (0x00A99610 0x00ABC080 0x00ABC1B0 0x00AC1020). The prepared texts there kept local chunk classes and a second text of the finders in each caller. The files of this kit cure the same copies without that: shared classes, and each finder is written once.
- **Measured against Fable.exe:** all 17 rows have all its bytes and all its call and data targets (exe.py: rows 17 equal to Fable.exe 17 other bytes 0 other target 0; retail.sh: 17 EQUAL).
- **Names:** all 17 stand in the three PDBs with their full decorated names. No name changes and none is descriptive. The inline GetStaticChunkType functions of the headers stand in FableWin.pdb and Ego_d.pdb.
- **Five shared headers change**; one switch goes (FABLE_RETAIL_C3DMESHFILEMATERIALCHUNK_FINDMAP_BODY, set by three rows, all in this kit). No row outside the kit gets another text by them (51 rows compared, 3 differ, all three in the kit).
- **No local class is left** in the 17 rows, no flag changes, and no object holds a copy that differs from its home.

## 1. What changes

17 rows. No function takes another name and no call gets another name. Shared headers: 5 edited, 0 new; see below.


**Not a plain rename.** The callers need the finders as calls to functions whose body the compiler sees. Four rows (0x00A99610, 0x00ABC080, 0x00ABC1B0, 0x00AC1020) had them as stand-ins under `#pragma auto_inline(off)`, on class families of their own, and these stand-ins came out as strong definitions beside the rows of the same functions, with other bytes (lines 375 to 378 and 381 to 383 of the table of the double definitions). 0x00AC1160 had the same through a header switch with `__declspec(noinline)`, and 0x00AC0E50 and 0x00AC0EE0 were helpers that took the address of these header bodies. The kit has 17 rows.

**Local classes replaced by shared headers.** These rows wrote their own copies of classes that have a shared header, or that more than one row needs.

| Row | Local classes at HEAD that are gone | Local classes that stay |
|---|---|---|
| 0x00A99110 | C3DAnimFileObjectChunk C3DAnimFileRootChunk CChunkedFileChunk CChunkedFileSuperChunk | none |
| 0x00A99610 | C3DAnimFileObjectChunk C3DAnimFileRootChunk C3DAnimFileSequenceChunk CChunkedFileSuperChunk CCountedPointer CMatrix3x4 CastTag SCountBlock | none |
| 0x00ABA980 | C3DMeshFilePrimitiveChunk C3DMeshFileSubMeshChunk CChunkedFileChunk CChunkedFileSuperChunk | none |
| 0x00ABAA10 | C3DMeshFilePrimitiveChunk C3DMeshFileSubMeshChunk CChunkedFileChunk CChunkedFileSuperChunk | none |
| 0x00ABAFE0 | C3DMeshFilePrimitiveChunk C3DMeshFileVerticesChunk CChunkedFileChunk CChunkedFileSuperChunk | none |
| 0x00ABB300 | C3DMeshFilePrimitiveChunk C3DMeshFileTrianglesChunk CChunkedFileChunk CChunkedFileSuperChunk | none |
| 0x00ABB390 | C3DMeshFilePrimitiveChunk C3DMeshFileTrianglesChunk CChunkedFileChunk CChunkedFileSuperChunk | none |
| 0x00ABC080 | C3DMeshFilePrimitiveChunk C3DMeshFileSubMeshChunk C3DMeshFileVerticesChunk C3DVertex2 CChunkedFileSuperChunk CCountedPointer CastTag SCountBlock | none |
| 0x00ABC1B0 | C3DMeshFilePrimitiveChunk C3DMeshFileSubMeshChunk C3DMeshFileTrianglesChunk C3DTriangle2 CChunkedFileSuperChunk CCountedPointer CastTag SCountBlock | none |
| 0x00AC0CE0 | C3DMeshFileMapChunk C3DMeshFileMaterialChunk CChunkedFileChunk CChunkedFileSuperChunk | none |
| 0x00AC0D70 | C3DMeshFileMapChunk C3DMeshFileMaterialChunk CChunkedFileChunk CChunkedFileSuperChunk | none |
| 0x00AC1020 | C3DMeshFileMapChunk C3DMeshFileMaterialChunk CCountedPointer CastTag SCountBlock | none |

**Edited headers and new switches** (off by default, no change for a row that does not set them):

| Header | Switch | What it does | Rows that set it |
|---|---|---|---|
| engine/C3DAnimFileObjectChunk.h | FABLE_RETAIL_C3DANIMFILEOBJECTCHUNK_FINDFIRST | engine/C3DAnimFileObjectChunk.h: FindFirstSequence() const is declared and GetStaticChunkType has its inline body, "AOBJ" | 0x00A99110 |
| engine/C3DAnimFileRootChunk.h | FABLE_RETAIL_C3DANIMFILEROOTCHUNK_DURATION | engine/C3DAnimFileRootChunk.h: GetNonLoopingDuration is declared | 0x00A99110 |
| engine/C3DMeshFileMaterialChunk.h | FABLE_RETAIL_C3DMESHFILEMATERIALCHUNK_FINDMAP | engine/C3DMeshFileMaterialChunk.h: GetMap, FindFirstMap and FindNextMap for a chunk that is not const are declared | 0x00AC0CE0 |
| engine/C3DMeshFilePrimitiveChunk.h | FABLE_RETAIL_C3DMESHFILEPRIMITIVECHUNK_STATICCHUNKTYPE | engine/C3DMeshFilePrimitiveChunk.h: GetStaticChunkType has its inline body, "PRIM" | 0x00ABA980 |
| engine/C3DMeshFileVerticesChunk.h | FABLE_RETAIL_C3DMESHFILEVERTICESCHUNK_STATICCHUNKTYPE | engine/C3DMeshFileVerticesChunk.h: the inline body of GetStaticChunkType that stands there, without the other members of its first switch | 0x00ABA980 |

**The file of 0x00ABA980** has nine functions of lib_3d_mesh_file_submesh.cpp in the order of the source lines: FindFirstPrimitive() const (160-164), FindNextPrimitive const (170-174), CountVertices (220-229), CountTriangles (235-249), PeekVertices (697-702), FindFirstTriangles() const (750-754), FindNextTriangles const (760-764), and GetCount of the vertices (1004-1006) and of the triangles (1125-1127). The last two are expanded in the counting functions, which used to read the vectors themselves.

**The file of 0x00AC0CE0** has six functions of lib_3d_mesh_file_material.cpp: GetMap (243-254), GetMap const (260-271), FindFirstMap (287-291), FindNextMap (297-301), FindFirstMap() const (307-311) and FindNextMap const (317-321).

**The file of 0x00A99110** has two functions of lib_3d_anim_file.cpp: GetNonLoopingDuration (210-217) and FindFirstObject() const (259-263).

**No device is needed.** In each file the finders stay calls on their own; `auto_inline(off)`, `noinline` and the helpers that took an address are gone, and no row has a flag or an Inline-budget line.

**The const forms.** fablewin_pdb_names.tsv has the decorated names in the order of the addresses, so the two pairs of source lines of each finder are told apart: the form for a chunk that is not const stands first.

**0x00AC0E50 and 0x00AC0EE0 become strong**, each with a line in TO_STRONG.tsv. Only 0x00AC1160 held copies of them.

**Shared headers.** engine/C3DMeshFileMaterialChunk.h: FABLE_RETAIL_C3DMESHFILEMATERIALCHUNK_FINDMAP_BODY goes, its three users are in this kit; a new switch _FINDMAP declares the three functions for a chunk that is not const. engine/C3DMeshFilePrimitiveChunk.h: a switch gives GetStaticChunkType its inline body ("PRIM", lib_3d_mesh_file_submesh.hpp line 243). engine/C3DMeshFileVerticesChunk.h: the body of GetStaticChunkType that is there has a second switch. engine/C3DAnimFileRootChunk.h declares GetNonLoopingDuration, and engine/C3DAnimFileObjectChunk.h declares FindFirstSequence() const and has GetStaticChunkType ("AOBJ", lib_3d_anim_file_object.hpp line 50), each behind a switch.

**Tests.** All 17 tests are written anew and link their row; the old ones were models or, for 0x00ABA370, called the function through the header; no test links without the object of its row now. The two tests of GetCount hand the row a block with the two pointers of the list. Each other test has its own chunks and its own functions in the place of the functions that the row calls, so it sees which form (const or not) is called. Each of these 15 tests counts the references, once with a tree that holds the chunks too and once without it. The tests of the five callers (0x00A99610 0x00ABC080 0x00ABC1B0 0x00AC1020 0x00AC1160) check that every reference that is not returned is given back, once; without the tree the block and the chunk of such a reference are freed exactly once. The tests of the ten finders check that the returned chunk has one reference more, that no other reference is left over, and that nothing is freed. 36 controls, each with one error in the row or in a header, all fail.

**Comments.** The head comments name the source lines of FableWin.pdb.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse.
- Slot names against the homes: all 0 slots of the 0 class tables in the objects of the kit were read; the function at each address of Fable.exe has the same name in the table and in its own row (0 others, 0 slots without a row).
- No used copy in the kit's objects differs from its home.

## 3. Open work

- The finders for a chunk that is not const in the same source files, and the rows that call the finders from other files, are as they were; some of them still have chunk classes of their own.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 17.
- Behaviour tests (`logs/kit_tests.log`): 17 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 17 rows pass, 0 stop.
- Call targets (step 4c): C_MESHCHUNK_1: 74 references, 0 BAD, 0 BAD VALUE, 0 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
- Row data (step 4d): C_MESHCHUNK_1: 17 rows read, 8 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 17 row objects, 0 clashes; 13 new self names, 0 identical pick-any copies elsewhere, 0 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 0; NONAME lines 0.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_MESHCHUNK_1 renamed homes 13 call sites 34 groups to look at 2. Both are calls at 0x00A8C23A and 0x00A8C333 (to 0x00ABA980 and 0x00ABAA10) in a function behind 0x00A8B990 that has no row yet; the script gives them to the row in front of it. 0x00A8B990 itself ends at 0x00A8BFE8.
- Local classes (`local_models.py`): 17 sources, 0 new models, OK.
- Access letters against the PDBs (`access.py`): 96 names, 0 wrong.
- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): passed on this build (`logs/precheck.log`, last line).
- **Selection change (step 7d).** 2 homes, 0x00AC0E50, 0x00AC0EE0, go from pick-any to strong: 2 with the reason in TO_STRONG.tsv (0x00AC0E50, 0x00AC0EE0).
- Full gate, all steps, on this stage: GATES_PASS on a6563bf74d (`logs/land_check.log`).

## Landing

- Queue subject: land: the finders of the mesh, material and animation file chunks stand in one file with the functions that call them (17 rows)
- Body: C3DMeshFileSubMeshChunk::CountVertices and CountTriangles, C3DMeshFileMaterialChunk::GetMap (the form that is not const) and C3DAnimFileRootChunk::GetNonLoopingDuration held strong second bodies of the finders that they call, with other bytes than the rows of these finders. FableWin.pdb has caller and finder in the same .cpp file each time. The 17 functions stand in three files now, in the order of their source lines, on the shared headers. The two const finders of the material were pick-any with their bodies in a header; they are strong now.
