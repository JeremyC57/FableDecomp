# C_WCURE_13: rows on the shared classes and the shared STLport text (navigation map, mesh optimiser, textures, particle programs), 75 rows

Account C link-first kit, from the combined order (names and wrong copies). No function changes: every row's own bytes are Fable.exe's before and after.

**On top: what needs reading**

- **0x00A695C0, the constructor of CVolumeTexture, goes from strong to pick-any** (HOME_CHANGE.tsv): FableWin.pdb has it on line 48 of the header lib_volume_texture.hpp.
- **42 homes are pick-any,** 41 of them as at HEAD. 34 are template functions, which every file that uses them writes: 0x009B7930 0x009B7AB0 0x009C75A0 0x009F7890 0x00A01290 0x00A0EBC0 0x00A0EC80 0x00A0EF90 0x00A0F040 0x00A13AF0 0x00A2CA70 0x00A725D0 0x00A72CC0 0x00A75010 0x00A750E0 0x00A752A0 0x00A81790 0x00A83D70 0x00A84270 0x00A84500 0x00A84690 0x00A84940 0x00A852B0 0x00A85560 0x00A85B90 0x00AD28E0 0x00AD5030 0x00AD5630 0x00AD7120 0x00AD7C20 0x00AD83A0 0x00AE7EF0 0x00AE7FA0 0x00CDD0A0. 7 are scalar deleting destructors (`??_G`), which the compiler makes itself in every file that needs them: 0x009C30B0 0x00A69590 0x00A97830 0x00A9D2C0 0x00ABFAA0 0x00B8B5B0 0x00C60A00. The last one is the inline constructor 0x00A695C0.
- **10 shared headers change,** only by new switches that are off by default. No layout changes. The list is below ("Shared headers").
- **Five copies in four rows differ from their homes and are not used by the row.** They differ the same way at HEAD. The list is below ("Copies that differ"). No used copy differs. HEAD has 150 such lines in these rows, 114 of them used.
- **Two rows keep the test of HEAD:** 0x00C5FF50 and 0x00C61610. Only copies of other functions changed there; the function itself equals Fable.exe, as at HEAD. Their tests hold a model and link without the object of the row. MODEL_TESTS.tsv lists them. Open work.
- **Six rows hold a strong copy of a function that has its home in another row.** The rows of HEAD have them in the same form. In Fable.exe the function stands once:
  - `IsPointInsideTriangleInThePlane` 0x00A58A60 in 0x00A593F0
  - `GFProcessBreath` 0x00A762A0 in 0x00A7AF60
  - `CVertexGroupBlock::IsProperSubsetOf` 0x00AD8CA0 in 0x00AD9770, `IsSubsetOf` 0x00AD8C30 in 0x00AD9980
  - `PKCBufferedReader::ReturnBuffer` 0x00C4AC70 in 0x00C4AEB0 and in its unwind row 0x01215D7A
- **0x00A69590 and 0x00ABFAA0 are thin rows now** (deleting destructors of `CVolumeTexture` and `C3DMeshMaterial`). They take in the files of 0x00A699D0 and 0x00ABF7B0, which hold the constructors too, so each pair has one class text, that of the shared header. HEAD's rows had a class of their own with a made-up empty constructor and a helper that called it. That made two rings in the link order (link_order_rings.tsv); the constructor in the object of the deleting destructor is the real one now.
- **0x00A9D2C0 is a thin row now.** It takes in the file of the constructor 0x00A9BBE0, as its neighbour 0x00A9D2A0 does with 0x00A9AD80, and has the flags of that file (/Gr). The helper of ours that made the compiler write this deleting destructor is gone. With it the row no longer writes the class table of the base, `CChunkedFileLoader` (0x0129E464); the landed row 0x00AA8D10 writes it, with its own function in slot 0.
- **One function, one strong copy (step 6b).** Rows of one file of the original are one text now, so that no row brings a second strong copy of a landed function:
  - 0x00A699D0 holds `CreateVolumeTexture`; 0x00A695C0, the constructor of `CVolumeTexture`, and 0x00A69590 are thin rows of it. The constructor is inline in the original (lib_volume_texture.hpp line 48 in FableWin.pdb), so its copy is pick-any now, in every object that has one.
  - 0x00C60A00, the deleting destructor of `CEAXBufferList`, joins as a thin row of 0x00C5FF50.
- **Five rows left the kit** and keep the text of HEAD: 0x00F3BDD0, 0x00F3D320, 0x00AC8170, 0x00A8B6C0 and 0x00A69E20. Their functions stand strong in landed files that this kit does not touch (0x00F3E120, 0x00AC8540, 0x00A8B990, 0x00A69F70).
- **0x00AB37F0 gets a helper that is not in Fable.exe,** marked "Fidelity: scaffolding, not retail". HEAD's row does not have it, and nobody calls it. It names `~CVertexStreamFormat` once, so that the deleting destructor 0x00A5E670 expands it, as in Fable.exe (48 bytes). Without the helper that copy has 30 bytes and is wrong. The landed row 0x00A5E650 has a helper of the same kind.
- **Text of their own that steers the compiler, which HEAD does not have, stands in five rows.** Each piece was taken out once and the row compiled again. The own function stays equal in every case; a copy does not:
  - `auto_inline(off)` round the destructor of the row. Without it the deleting destructor, which calls it in Fable.exe, has it expanded: 0x009BC8F0 (0x0042DB60: 36 bytes instead of 30), 0x00A127D0 (0x006A6BA0: 62 instead of 30), 0x00AC3B80 (0x00A96000: 87 instead of 30).
  - `optimize` (size mode) for one copy, because its home is size code: 0x009E8C10 (`CPersistTraits<unsigned long>::TransferIn` 0x005D8167), 0x00A4EFC0 (`vector<unsigned char>::erase` 0x00485B18, with its helper `__copy_ptrs`; without the helper the copy has 35 other bytes).
- **0x00AD9770 is compiled with `#define for if (0) { } else for`,** as in the unit of retail: the debug code of the same function in FableWin.exe (0x034F9740) has the test of this macro in front of both loops, and both loops ask `Blocks.size()` there. With a bare `for` the row has 362 bytes instead of 280.
- **Four rows declare a specialization without a body,** so that the compiler calls the function and writes no copy of it:
  - 0x009CEAE0: `_M_erase` of the tree with the key `CCharString`: without the line the copies differ: 0x00579435 (59 bytes).
  - 0x00AD9770: `operator=` of `vector<unsigned long>`: without the line the copies differ: 0x0045BC09 (243 bytes).
  - 0x00AD9980: `operator=` of `vector<unsigned long>`: without the line the copies differ: 0x0045BC09 (243 bytes).
  - 0x00AE3C30: `_M_fill_insert` of `vector<long>`: without the line the copies differ: 0x00440F00 (281 bytes).
- **26 rows get the compiler flag /Gr, three of them /GS too.** HEAD has neither. 0x00A9D2C0 has it because the file that it takes in has it; the row is equal without it too. What the others are without the flag:
  - /Gr: 0x009C75A0: row 297 bytes instead of 274.
  - /Gr: 0x00A01290: row 310 bytes instead of 296.
  - /Gr: 0x00A0F040: row 669 bytes instead of 663.
  - /Gr: 0x00A13AF0: copies 0x00A139B0 (258 bytes).
  - /Gr: 0x00A48F10: copies 0x00A4A710 (274 bytes).
  - /Gr: 0x00A725D0: copies 0x00A70CB0 (468 bytes).
  - /Gr: 0x00A72CC0: row 274 bytes instead of 258.
  - /Gr: 0x00A75010: row 216 bytes instead of 203; copies 0x00514EB0 (92 bytes).
  - /Gr: 0x00A750E0: row 321 bytes instead of 308; copies 0x00514EB0 (92 bytes).
  - /Gr: 0x00A752A0: copies 0x00514EB0 (92 bytes), 0x00A75010 (216 bytes), 0x00A750E0 (321 bytes).
  - /Gr: 0x00A793D0 0x00A79680 0x00A84500: copies 0x00A838F0 (258 bytes).
  - /Gr: 0x00A81790: row 258 bytes instead of 253.
  - /Gr: 0x00A83D70: row 281 bytes instead of 268.
  - /Gr: 0x00A84270: row 276 bytes instead of 258.
  - /Gr: 0x00A84690: row 289 bytes instead of 260.
  - /Gr: 0x00A84940: row 296 bytes instead of 285.
  - /Gr: 0x00A852B0: copies 0x00A84C20 (226 bytes).
  - /Gr: 0x00A85560: copies 0x00A83170 (92 bytes), 0x00A83A30 (92 bytes).
  - /Gr: 0x00A85B90: row 307 bytes instead of 289; copies 0x00A83170 (92 bytes), 0x00A83A30 (92 bytes), 0x00A851E0 (96 bytes).
  - /GS: 0x00A90900 0x00A97830 0x00AE3C30: copies 0x00A96F00 (299 bytes).
  - /Gr: 0x00A90900 0x00A97830: copies 0x005149F0 (291 bytes), 0x00A71550 (225 bytes), 0x00A96F00 (330 bytes), 0x00A97BE0 (255 bytes).
  - /Gr: 0x00AD9980: copies 0x00ADCA30 (347 bytes), 0x00ADCE60 (256 bytes).
  - /Gr: 0x00AE3C30: copies 0x009B71B0 (251 bytes), 0x00A71550 (225 bytes), 0x00A96F00 (330 bytes), 0x00AE6F90 (251 bytes).
- **27 rows set shared switches that steer the compiler or give a copy its bytes.** The table "Switches that steer" has every one with what happens without it. A row that sets one of these switches at HEAD already is not named again in the table.
- **0x009E8C10 writes `CPersistTraits<CRGBColour>::TransferIn` as a specialization of the shared template.** HEAD wrote the whole class again for this colour.
- **The deque rows 0x00A0EBC0 0x00A0EC80 0x00A0EF90 0x00A0F040 take the bodies that two of them need from stlport/fable_deque.h** (`__uninitialized_fill`, `__copy_backward_aux`, `copy_backward`), and the iterator and the range erase too; `__copy_backward` is the landed one of stlport/fable_containers.h. What only one row needs stands in that row: `__uninitialized_copy_fill`, `__uninitialized_fill_copy`, and `copy` with `__copy_aux` in 0x00A0F040. No template body stands in two rows of the kit (twicebody.py: 0).
- **Two unwind rows, 0x01215D7A and 0x01216410, get one more sentence in their comment** (what the code destroys). Their code comes from the file of the parent, 0x00C4AEB0 and 0x00C61610, which changes.
- **One new `forceinline` in a shared header:** the empty destructor of C3DMeshMaterial in engine/C3DMeshMaterial.h (FABLE_FORCEINLINE), behind the new switch FABLE_RETAIL_C3DMESHMATERIAL_CTOR, for the row 0x00ABF7B0. Without it the deleting destructor 0x00ABFAA0 is 30 bytes with a call instead of the 70 bytes of Fable.exe.
- **SELF_ADD.tsv** marks the two unwind rows 0x01215D7A and 0x01216410 with the name of their parent. They have no line in self_symbols.tsv at HEAD, and the kit adds none. The file only tells the readers of Fable.exe (exe.py, retail.sh) that these two rows are a block inside the parent, not a function of their own.
- **Three switches of stlport/fable_deque.h have no user in this kit:** FABLE_RETAIL_STLP_DEQUE_MDECREMENT_BODY_ONE, ..._COPY_CTOR_DECL_ONLY_ONE and ..._DTOR_EXPANDED_ONE. They are for C_ONE_08 (row 0x005959AB), which is accepted and lands after this kit; both kits have one joint text of the header.

## 1. What changes

75 rows. 0 functions take another name; the others keep theirs and only call by better names. Shared headers: 10 edited, 0 new; see below.


**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe :

| Target | Name | Rows |
|---|---|---|

**Flags.** CompilerFlags of the catalog (CATALOG_EDITS.tsv): 0x009C75A0 - -> /O2 /Oy /W3 /Gr, 0x00A01290 - -> /O2 /Oy /W3 /Gr, 0x00A0F040 - -> /O2 /Oy /W3 /Gr, 0x00A13AF0 - -> /O2 /Oy /W3 /Gr, 0x00A48F10 - -> /O2 /Oy /W3 /Gr, 0x00A725D0 - -> /O2 /Oy /W3 /Gr, 0x00A72CC0 - -> /O2 /Oy /W3 /Gr, 0x00A75010 - -> /O2 /Oy /W3 /Gr, 0x00A750E0 - -> /O2 /Oy /W3 /Gr, 0x00A752A0 - -> /O2 /Oy /W3 /Gr, 0x00A793D0 - -> /O2 /Oy /W3 /Gr, 0x00A79680 - -> /O2 /Oy /W3 /Gr, 0x00A81790 - -> /O2 /Oy /W3 /Gr, 0x00A83D70 - -> /O2 /Oy /W3 /Gr, 0x00A84270 - -> /O2 /Oy /W3 /Gr, 0x00A84500 - -> /O2 /Oy /W3 /Gr, 0x00A84690 - -> /O2 /Oy /W3 /Gr, 0x00A84940 - -> /O2 /Oy /W3 /Gr, 0x00A852B0 - -> /O2 /Oy /W3 /Gr, 0x00A85560 - -> /O2 /Oy /W3 /Gr, 0x00A85B90 - -> /O2 /Oy /W3 /Gr, 0x00A90900 - -> /O2 /Oy /W3 /Gr /GS, 0x00A97830 - -> /O2 /Oy /W3 /Gr /GS, 0x00A9D2C0 - -> /O2 /Oy /W3 /Gr, 0x00AD9980 - -> /O2 /Oy /W3 /Gr, 0x00AE3C30 - -> /O2 /Oy /W3 /Gr /GS.

**Not a plain rename.** The rows declared classes for themselves: 378 classes, structures and enums in 52 rows, all but 9 of them under the name of a class that a shared header has; most of them were a private copy of the STLport vector, list, tree or deque. Two are left (see "Local classes"). Because of these private copies and of missing flags, 113 copies of other functions that the rows use did not have the bytes of Fable.exe. They are right now, or they left the object because the row only calls them. The kit has 75 rows.

**Callees and data under their right names.** The rows of the kit reach these addresses by another name than before.

| Address | Name before | Name now | Rows |
|---|---|---|---|
| 0x00A5A9D0 | `??$transform@PBVC3DVector@@V?$back_insert_iterator@V?$vector@VC2DVector@@V?$allocator@VC2DVector@@@std@@@std@@@std@@VCTransformWorldCoordsToPlaneCoords@?A0x4e280f70@@@std@@YI?AV?$back_insert_iterator@V?$vector@VC2DVector@@V?$allocator@VC2DVector@@@std@@@std@@@0@PBVC3DVector@@0V10@VCTransformWorldCoordsToPlaneCoords@?A0x4e280f70@@@Z` | `??$transform@PBVC3DVector@@V?$back_insert_iterator@V?$vector@VC2DVector@@V?$allocator@VC2DVector@@@std@@@std@@@std@@VCTransformWorldCoordsToPlaneCoords@?A0x405ed324@@@std@@YI?AV?$back_insert_iterator@V?$vector@VC2DVector@@V?$allocator@VC2DVector@@@std@@@std@@@0@PBVC3DVector@@0V10@VCTransformWorldCoordsToPlaneCoords@?A0x405ed324@@@Z` | 0x00A593F0 |

**Five callees keep an older name at their home.** The rows call them by the name that the shared headers give. The home row has another name at HEAD and is not in this kit. The bytes of the copy and of the home are equal, and the calls reach these addresses in Fable.exe.

| Address | Name of the home at HEAD | Name in the rows | Row |
|---|---|---|---|
| 0x009E9900 | `??$__copy@PBEV?$back_insert_iterator@V?$vector@E@std@@@std@@H@std@@YI?AV?$back_insert_iterator@V?$vector@E@std@@@0@PBE0V10@ABUrandom_access_iterator_tag@0@PAH@Z` | `??$__copy@PBEV?$back_insert_iterator@V?$CArray@E@@@std@@H@std@@YI?AV?$back_insert_iterator@V?$CArray@E@@@0@PBE0V10@ABUrandom_access_iterator_tag@0@PAH@Z` | 0x009E9760 |
| 0x00A00460 | `??$__copy_backward_ptrs@VCGraphicInfo@@@std@@YIPAVCGraphicInfo@@PAV1@00ABU__false_type@0@@Z` | `??$__copy_backward_ptrs@PAVCGraphicInfo@@PAV1@@std@@YIPAVCGraphicInfo@@PAV1@00ABU__false_type@0@@Z` | 0x00A01290 |
| 0x00A82AC0 | `??$__copy_ptrs@PBV?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@PAV12@@std@@YIPAV?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@0@PBV10@0PAV10@ABV__false_type@0@@Z` | `??$__copy_ptrs@PBV?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@PAV12@@std@@YIPAV?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@0@PBV10@0PAV10@ABU__false_type@0@@Z` | 0x00A83D70 |
| 0x00A82000 | `??$__copy@PAV?$pair@_KV?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@@std@@PAV12@H@std@@YIPAV?$pair@_KV?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@@0@PAV10@00ABVrandom_access_iterator_tag@0@PAH@Z` | `??$__copy@PBU?$pair@_KV?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@@std@@PAU12@H@std@@YIPAU?$pair@_KV?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@@0@PBU10@0PAU10@ABUrandom_access_iterator_tag@0@PAH@Z` | 0x00A84940 |
| 0x009B71B0 | `?_M_insert_overflow@?$vector@U?$pair@VCCharString@@K@std@@V?$allocator@U?$pair@VCCharString@@K@std@@@2@@std@@QAEXPAU?$pair@VCCharString@@K@2@ABU32@ABU__false_type@2@I_N@Z` | `?_M_insert_overflow@?$vector@U?$pair@VCCharString@@K@std@@V?$allocator@U?$pair@VCCharString@@K@std@@@2@@std@@IAEXPAU?$pair@VCCharString@@K@2@ABU32@ABU__false_type@2@I_N@Z` | 0x00AE3C30 |

**Local classes replaced by shared headers.** These rows wrote their own copies of classes that have a shared header, or that more than one row needs.

| Row | Local classes at HEAD that are gone | Local classes that stay |
|---|---|---|
| 0x009B7930 | CArray CKeyPairCompareLess CVectorMap __false_type allocator pair vector | none |
| 0x009B7AB0 | CKeyPairCompareLess CVectorMap _STLP_alloc_proxy _Vector_base __false_type allocator pair vector | none |
| 0x009BC8F0 | CXMVPlayerBuffers | none |
| 0x009C75A0 | CBufferChunk CFileInstaller _STLP_alloc_proxy _Vector_base __false_type allocator vector | none |
| 0x009E9760 | CAFile CArray CBaseClassNonCopyable CDiskFileWin32 CMemoryFile CWideString _BothPtrType _STLP_alloc_proxy _Vector_base __false_type __true_type allocator back_insert_iterator bidirectional_iterator_tag forward_iterator_tag input_iterator_tag output_iterator_tag random_access_iterator_tag vector | none |
| 0x00A01290 | CGraphicHeader CGraphicInfo _STLP_alloc_proxy _Vector_base __false_type allocator vector | none |
| 0x00A0EBC0 | C2DVector _Const_traits _Deque_iterator _Deque_iterator_base _Nonconst_traits __false_type allocator random_access_iterator_tag | none |
| 0x00A0EC80 | C2DVector _Const_traits _Deque_iterator _Deque_iterator_base _Nonconst_traits __false_type allocator random_access_iterator_tag | none |
| 0x00A0EF90 | C2DVector _Deque_iterator _Deque_iterator_base _Nonconst_traits __false_type random_access_iterator_tag | none |
| 0x00A0F040 | C2DVector _Const_traits _Deque_base _Deque_iterator _Deque_iterator_base _Nonconst_traits _STLP_alloc_proxy __false_type allocator deque random_access_iterator_tag | none |
| 0x00A127D0 | CIVCountedPointer CPhysicsMesh CPhysicsMeshObject | none |
| 0x00A13AF0 | CKeyPairCompareLess CVectorMap _STLP_alloc_proxy _Vector_base __false_type allocator pair vector | none |
| 0x00A2CA70 | CPhysicsMeshInfo _STLP_alloc_proxy _Vector_base __false_type allocator random_access_iterator_tag vector | none |
| 0x00A67DD0 | CVolumeTexture IDirect3DVolumeTexture9 | none |
| 0x00A69590 | CVolumeTexture | none |
| 0x00A695C0 | CVolumeTexture | none |
| 0x00A725D0 | CArray _STLP_alloc_proxy _Vector_base allocator forward_iterator_tag vector | none |
| 0x00A72CC0 | C3DMeshVolume CCharString _STLP_alloc_proxy _Vector_base __false_type allocator pair vector | none |
| 0x00A75010 | C2DLineF CArray _STLP_alloc_proxy _Vector_base __false_type allocator vector | none |
| 0x00A750E0 | C2DLineF C2DVector CArray _STLP_alloc_proxy _Vector_base __false_type allocator random_access_iterator_tag vector | none |
| 0x00A752A0 | C2DLineF C2DVector CArray _STLP_alloc_proxy _Vector_base allocator pair vector | none |
| 0x00A81790 | C2DBoxF _STLP_alloc_proxy _Vector_base __false_type allocator random_access_iterator_tag vector | none |
| 0x00A83D70 | C2DLineF C2DVector _STLP_alloc_proxy _Vector_base __false_type allocator list vector | none |
| 0x00A84270 | C2DLineF C2DVector _Const_traits _List_base _List_iterator _List_iterator_base _List_node _List_node_base _Nonconst_traits _STLP_alloc_proxy _Vector_base __false_type allocator list vector | none |
| 0x00A84500 | CKeyPairCompareLess CVectorMap _STLP_alloc_proxy _Vector_base __false_type allocator pair vector | none |
| 0x00A84690 | C2DLineF C2DVector _Const_traits _List_base _List_iterator _List_iterator_base _List_node _List_node_base _Nonconst_traits _STLP_alloc_proxy _Vector_base __false_type allocator list vector | none |
| 0x00A84940 | C2DLineF C2DVector _STLP_alloc_proxy _Vector_base __false_type allocator list pair random_access_iterator_tag vector | none |
| 0x00A852B0 | C2DLineF C2DVector CKeyPairCompareLess CVectorMap _Const_traits _List_base _List_iterator _List_iterator_base _List_node _List_node_base _Nonconst_traits _STLP_alloc_proxy _Vector_base __false_type allocator list pair vector | none |
| 0x00A85560 | C2DLineF C2DVector CArray CKeyPairCompareLess CNavQuadTree CNavigationLayer CVectorMap _STLP_alloc_proxy _Vector_base __false_type __true_type __type_traits allocator list pair vector | none |
| 0x00A85B90 | C2DLineF C2DVector CArray CKeyPairCompareLess CNavQuadTree CNavigationLayer CVectorMap __false_type allocator list pair vector | none |
| 0x00A90900 | CDeviceIndependent | CTriangleList |
| 0x00AB37F0 | CVertexStreamFormat SZeroed | none |
| 0x00ABF7B0 | C3DMeshMaterial CCharString | none |
| 0x00ABFAA0 | C3DMeshMaterial CCharString CSharedPointer SSharedBlock | none |
| 0x00AC3B80 | C3DClothPrimitive | none |
| 0x00AC8720 | COptimisedVertex _Const_traits _Nonconst_traits _Rb_global _Rb_tree _Rb_tree_base_iterator _Rb_tree_iterator _Rb_tree_node _Rb_tree_node_base _STLP_alloc_proxy _Select1st allocator less map pair | none |
| 0x00AC97D0 | COptimisedVertex _Const_traits _Nonconst_traits _Rb_global _Rb_tree _Rb_tree_base _Rb_tree_base_iterator _Rb_tree_iterator _Rb_tree_node _Rb_tree_node_base _STLP_alloc_proxy _Select1st allocator less map pair | none |
| 0x00AD28E0 | _Const_traits _Identity _Nonconst_traits _Rb_global _Rb_tree _Rb_tree_base_iterator _Rb_tree_iterator _Rb_tree_node _Rb_tree_node_base _STLP_alloc_proxy _Select1st allocator less pair | none |
| 0x00AD5030 | CContractionReference _Const_traits _Identity _Nonconst_traits _Rb_global _Rb_tree _Rb_tree_base_iterator _Rb_tree_iterator _Rb_tree_node _Rb_tree_node_base _STLP_alloc_proxy _Select1st allocator less pair | none |
| 0x00AD5630 | CContractionReference CEngineTextureMorph _Const_traits _Identity _Nonconst_traits _Rb_global _Rb_tree _Rb_tree_base _Rb_tree_base_iterator _Rb_tree_iterator _Rb_tree_node _Rb_tree_node_base _STLP_alloc_proxy _Select1st _Vector_base allocator less pair vector | none |
| 0x00AD7C20 | CUniqueVertex _STLP_alloc_proxy _Vector_base __false_type allocator random_access_iterator_tag vector | none |
| 0x00AD83A0 | COptimisedSubMesh _STLP_alloc_proxy _Vector_base __false_type __true_type __type_traits allocator vector | none |
| 0x00AD9770 | CVertexGroupBlockList | none |
| 0x00AD9980 | CVertexGroupBlockList CVertexGroupBlockOptimiser | none |
| 0x00AE18C0 | C3DVector C4DVector CDataOutputStream CParticleSimulation | none |
| 0x00AE3360 | C2DVector C3DBoundingBox C3DClothRenderVertex C3DGroup2 C3DQuad2 C3DTriangle2 C3DVertexBlend2 C4DVector CCharString CLoopBegin CMemoryDataOutputStream CMovableResource CMovableResourceMemoryPool CParticleProgram CParticleSimulation | none |
| 0x00AE7EF0 | C3DGroup2 C3DVertexBlend2 | none |
| 0x00AE7FA0 | C3DGroup2 C3DVertexBlend2 | none |
| 0x00C60A00 | CCodaObjectBase CEAXBufferList | none |
| 0x00CDD0A0 | CPersistContext_TransferableVector CPersistContext_TransferableVectorGenericType CPersistTraits _STLP_alloc_proxy _Vector_base allocator vector | none |
| 0x00ED83C0 | CV_TalentlessBardScript QuestData | none |

**Edited headers and new switches** (off by default, no change for a row that does not set them):

| Header | Switch | What it does | Rows that set it |
|---|---|---|---|
| engine/C3DMeshMaterial.h | FABLE_RETAIL_C3DMESHMATERIAL_CTOR | the base class of the type information, the counted pointer Filenames in its own type, and the constructor; same layout | 0x00ABF7B0 |
| engine/C3DPrimitive2.h | FABLE_RETAIL_CDEVICEINDEPENDENT_ADDTRIANGLELIST_POINTER | the inline AddTriangleList that takes a counted pointer (FableWin.pdb) | 0x00A90900 |
| engine/CParticleProgram.h | FABLE_RETAIL_CPARTICLEPROGRAM_CLEAR_DECL | declares Clear | 0x00AE3360 |
| engine/CParticleSimulation.h | FABLE_RETAIL_CPARTICLESIMULATION_WRITEVECTORARRAY | declares WriteVectorArray | 0x00AE18C0 |
| engine/CVertexGroupBlockOptimiser.h | FABLE_RETAIL_CVERTEXGROUPBLOCKLIST_SUBSETS | the inline AddBlock, and RemoveAllSubsets declared (FableWin.pdb, Ego_r.pdb) | 0x00AD9770 0x00AD9980 |
| engine/CVertexStreamFormat.h | FABLE_RETAIL_CVERTEXSTREAMFORMAT_CTOR_DECL | declares the constructor, so that the row gives its body | 0x00AB37F0 |
| engine/CVolumeTexture.h | FABLE_RETAIL_CVOLUMETEXTURE_CTORS_DECL | the base class of the type information, both constructors declared, and the call of Uninitialise in the destructor in place | 0x00A67DD0 |
| engine/CXMVPlayerBuffers.h | FABLE_RETAIL_CXMVPLAYERBUFFERS_BASE | the base class CBaseClassNonCopyable of the type information; same layout | 0x009BC8F0 |
| engine/QuadricOptimiserTypes.h | FABLE_RETAIL_QUADRIC_COPTIMISEDVERTEX_REMAPGROUPS | declares RemapGroups | 0x00AC97D0 |
| stlport/fable_deque.h | FABLE_RETAIL_STLP_DEQUE_COPY_BACKWARD_BODIES | the bodies of __copy_backward_aux and copy_backward for iterators that are no pointers | 0x00A0EF90 0x00A0F040 |
| stlport/fable_deque.h | FABLE_RETAIL_STLP_DEQUE_COPY_CTOR_DECL_ONLY_ONE | comes with C_ONE_08: declares the copy constructor | none by itself: another switch or header sets it |
| stlport/fable_deque.h | FABLE_RETAIL_STLP_DEQUE_DTOR_EXPANDED_ONE | comes with C_ONE_08: the body of the destructor, expanded | none by itself: another switch or header sets it |
| stlport/fable_deque.h | FABLE_RETAIL_STLP_DEQUE_ERASE_BODY | the iterator arithmetic, size() and erase(first, last) of STLport 4.6 | 0x00A0F040 |
| stlport/fable_deque.h | FABLE_RETAIL_STLP_DEQUE_MDECREMENT_BODY_ONE | comes with C_ONE_08: the body of _M_decrement | none by itself: another switch or header sets it |
| stlport/fable_deque.h | FABLE_RETAIL_STLP_DEQUE_UNINIT_FILL_BODY | the body of __uninitialized_fill | 0x00A0EBC0 0x00A0EC80 |

**What to read.**

- **Navigation map:** 0x00A75010 to 0x00A85B90. The vectors, lists and maps of `CNavQuadTree` come from stlport/fable_containers.h and engine/CNavQuadTree.h. The STLport rows here need /Gr: Fable.exe passes the arguments of the STLport helpers in registers.
- **Mesh optimiser:** 0x00AC8720 to 0x00AD9980. `COptimisedVertex`, `COptimisedSubMesh` and `CVertexGroupBlockOptimiser` are the shared classes now.
- **0x00A90900 `CDeviceIndependent::AddTriangleList` and 0x00A97830:** one text. `CTriangleList` has no shared header and stays in the row.
- **0x00A67DD0 and 0x00A695C0, the constructors of `CVolumeTexture`, with 0x00A69590 and 0x00A699D0:** the class has its base now, and the destructor is expanded in the deleting destructor, as in Fable.exe. 0x00ABF7B0 and 0x00ABFAA0 do the same for `C3DMeshMaterial`.
- **0x00C4AEB0 `PKCBufferedReader::WaitForSlot`:** the private body of `CDebugBreak` with its `auto_inline(off)` is gone.
- **0x00A0F040 `deque<C2DVector>::erase`:** the body is the text of STLport 4.6, in the shared header behind a switch.

**Copies that differ.** None of them is used by the row, and all of them differ at HEAD too.

| row | copy | home |
|---|---|---|
| 0x009CEAE0 | `vector<unsigned long>::erase(first, last)` | 0x0046496F |
| 0x009CEAE0 | `clear` of the tree with the key `CCharString` | 0x005795C3 |
| 0x00A4EFC0 | `fill_n` for unsigned char | 0x0040E3A0 |
| 0x00A593F0 | `C3DVector::Cross` | 0x00C25860 |
| 0x00AE3360 | `vector<long>::clear` | 0x00485D1A |

**Local classes.** No row declares a class that a shared header has. Two classes without a shared header stay: `N3DPrimitive::CTriangleList` in 0x00A90900 (32 bytes in Fable.exe: `push 0x20` at 0x00A90907) and `CTransformWorldCoordsToPlaneCoords` in 0x00A593F0 (a function object in the unnamed namespace, as in the PDB).

**Switches that steer.** What the text of each switch holds: I = `noinline` or `FABLE_FORCEINLINE`, M = an `optimize` pragma, S = a comment that calls the text scaffolding, B = none of these, but the switch shows or hides the body of a function or sets its calling convention. The last column says what the row is without the switch; "copies" names the homes of the copies that then differ from Fable.exe, with the length of the wrong copy.

| switch | text | rows: without it |
|---|---|---|
| FABLE_RETAIL_C3DMESHMATERIAL_CTOR | I | 0x00ABF7B0: the row does not compile |
| FABLE_RETAIL_CCODAOBJECTBASE_INLINE_DTOR | B | 0x00C5FF50 0x00C61610: copies 0x00C3C840 (30 bytes) |
| FABLE_RETAIL_CDATAOUTPUTSTREAM | S | 0x00AE18C0: the row does not compile |
| FABLE_RETAIL_CGRAPHICDATABANK_SURFACECOMPOSITION | I | 0x00A01290: the row does not compile |
| FABLE_RETAIL_CMEMORYFILE | S | 0x009E9760: the row does not compile |
| FABLE_RETAIL_CNAVQUADTREE | I | 0x00A85560 0x00A85B90: the row does not compile |
| FABLE_RETAIL_COPTIMISEDSUBMESH_PASS22 | S | 0x00AD83A0: the row does not compile |
| FABLE_RETAIL_CPARTICLEPROGRAM | I | 0x00AE3360: the row does not compile |
| FABLE_RETAIL_CPARTICLEPROGRAM_READ_PASS24 | I | 0x00AE3360: the row does not compile |
| FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE | I | 0x009B7930 0x009B7AB0 0x00A13AF0 0x00A84500 0x00A852B0: the row does not compile |
| FABLE_RETAIL_PROJECTILE_COUNTED_DTOR_PASS30 | I | 0x00ABF7B0: copies 0x00ABFAA0 (54 bytes) |
| FABLE_RETAIL_STLP_BOOL_VECTOR_SIZE_OWNERS_PASS26 | I M S | 0x00AD9980: copies 0x00450CCC (48 bytes), 0x00451583 (82 bytes)<br>0x00CDD0A0 0x00ED83C0: copies 0x00467686 (85 bytes), 0x004676BB (58 bytes) |
| FABLE_RETAIL_STLP_COPY_GENERIC_INLINE | B | 0x009E9760: row 69 bytes instead of 76 |
| FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL | B | 0x00AD83A0: row 49 bytes instead of 37 |
| FABLE_RETAIL_STLP_PASS22_COPY_BACKWARD_FASTCALL | B | 0x00A0EF90: copies 0x00A0ED80 (121 bytes) |
| FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY | M S | 0x00A7AF60 0x00AC8720 0x00AC97D0 0x00AD28E0 0x00AD5030 0x00AD5630: copies 0x004294E2 (64 bytes) |
| FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27 | M S | 0x00AC8720 0x00AC97D0 0x00AD28E0 0x00AD5030 0x00AD5630: copies 0x004292C0 (54 bytes) |
| FABLE_RETAIL_STLP_ULONG_LONG_MFIND_SIZE_PASS28 | M S | 0x00AD9770 0x00AD9980: copies 0x005D83B3 (56 bytes) |
| FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_OUTOFLINE_BODY | B | 0x00A725D0: row 171 bytes instead of 153 |
| FABLE_RETAIL_STLP_VECTOR_RANGE_INSERT | I | 0x00A725D0: the row does not compile |
| FABLE_RETAIL_STLP_VECTOR_RESERVE | I | 0x00A725D0: row 171 bytes instead of 153 |
| FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE | I | 0x00CDD0A0: row 95 bytes instead of 27 |
| FABLE_RETAIL_STRIPIFIER_BOOL_FILL_CALL_PASS33 | I | 0x00AD9980: row 404 bytes instead of 416 |
| FABLE_RETAIL_VERTEX_BLOCK_BOOL_FILL_PASS30 | I M | 0x00AD9980: copies 0x00451583 (82 bytes) |

**Headers with the new switches off** give the text of HEAD (compared line by line), but for one assert in engine/CXMVPlayerBuffers.h: it keeps its old number (`FABLE_STATIC_ASSERT_AT`), because lines came in above it.

**Tests.** 73 rows have a test that links the object of the row and runs its function; without the object the test does not link. 0x00A48F10 0x00A793D0 0x00A79680 keep HEAD's test, which does the same; 0x00A4EFC0 has HEAD's test without the second copy of the function that stood in it. The two unwind rows are tested with an exception that is thrown through the function. Control. 6,507 objects with one changed instruction each in the function of the row: the tests failed on 5,253 and passed on 1,254. Every row has changed objects that fail. The changed objects that pass are listed in controls.tsv. They are sorted by the kind of the instruction; they were not proven one by one. The most stand in 0x00A4EFC0 (HEAD's test, 224 of 746) and 0x009C0880 (187 of 407). Why so many pass in 0x009C0880. The constructor makes 22 appends one after the other, and each has code for "there is room" and code for growth. The vectors start empty, so each append always takes the same way: 9 grow, 13 find room. 111 of the changes stand in the way that is not taken. The other 76 have no effect in the way that is taken: 32 change a value on the stack that only growth reads, 14 compare with another address that is unequal too, 9 read the end pointer, which equals the finish there, 9 move the address of the empty tag, 9 make a true flag 5 instead of 1, 2 change a register that the growth call does not take, and 1 removes a zero that is written over.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse; better in 0x009BC8F0, 0x009C0880, 0x009C30B0, 0x00A127D0, 0x00A67DD0, 0x00A695C0, 0x00A699D0, 0x00A9D2C0, 0x00AB37F0, 0x00ABF7B0, 0x00AC3B80, 0x00B891B0, 0x00B8B5B0.
- Slot names against the homes: all 118 slots of the 23 class tables in the objects of the kit were read; the function at each address of Fable.exe has the same name in the table and in its own row (0 others, 0 slots without a row).
- No used copy in the kit's objects differs from its home.
- Unused copies that differ from their home, the same as at HEAD: nothing in the object refers to them (open work):
  - `?clear@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@K@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@K@std@@@3@U?$less@VCCharString@@@3@V?$allocat` (home 0x005795C3) in 0x009CEAE0
  - `?erase@?$vector@KV?$allocator@K@std@@@std@@QAEPAKPAK0@Z` (home 0x0046496F) in 0x009CEAE0
  - `??$fill_n@I@std@@YIPAEPAEIABE@Z` (home 0x0040E3A0) in 0x00A4EFC0
  - `?Cross@C3DVector@@QBE?BV1@ABV1@@Z` (home 0x00C25860) in 0x00A593F0
  - `?clear@?$vector@JV?$allocator@J@std@@@std@@QAEXXZ` (home 0x00485D1A) in 0x00AE3360

## 3. Open work

- 0x00C5FF50 and 0x00C61610 keep the test of HEAD, which holds a model of the function.
- The strong second copies named on top stay as they are at HEAD.
- The five callees above need the name of the shared headers at their homes.
- Landed rows outside this kit still call two renamed homes by an older name; each call has its own line in reloc_bindings.tsv: 0x009C7850 (0x009C75A0), 0x00A85740 and 0x00A85870 (0x00A83D70).

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 75.
- Behaviour tests (`logs/kit_tests.log`): 75 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 23 rows pass, 0 stop.
- Call targets (step 4c): C_WCURE_13: 870 references, 0 BAD, 0 BAD VALUE, 9 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 2 funclet rows left out
- Row data (step 4d): C_WCURE_13: 75 rows read, 105 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 75 row objects, 0 clashes; 43 new self names, 24 identical pick-any copies elsewhere, 0 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 0; NONAME lines 0.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_WCURE_13 renamed homes 45 call sites 49 groups to look at 7
- Local classes (`local_models.py`): 73 sources, 0 new models, OK.
- Access letters against the PDBs (`access.py`): 2122 names, 0 wrong.
- The builder's check (`LAND_BUILDER=1 land_check.sh`: steps 0 to 6b, the tracker and the size guard) passed on FullDecomp-C ae229cd57f (`logs/land_check.log`, last line). Steps 7b, 7c and 7d and the selection report were read ahead on its objects, without a stop. Fable.exe was read twice on the same objects (exekit.sh): the first time 0x00A593F0 was named, because one name in it holds the number of an unnamed namespace, which is known only from the built object; with the two names proven by nameshere.py all 75 rows are equal, bytes and targets.
- **Selection change (step 7d).** 1 homes, 0x00A695C0, go from strong to pick-any: 1 with the reason in HOME_CHANGE.tsv (0x00A695C0).
- The builder's check (LAND_BUILDER=1: steps 0 to 6b, the tracker, the size guard) passed on this stage on ae229cd57f (`logs/land_check.log`); the full gate runs once, at the landing.

## Landing

- Queue subject: land: navigation map, mesh optimiser, texture and particle program rows use the shared classes and the shared STLport text (75 rows)
- Body: The rows use the shared classes and the shared vector, list, tree and deque instead of private copies. 10 shared headers get declarations and small bodies behind switches that are off by default.
- stlport/fable_deque.h is one joint text with C_ONE_08. This kit goes first, so it brings the whole text; C_ONE_08 finds it at HEAD. Either order gives the same file.
