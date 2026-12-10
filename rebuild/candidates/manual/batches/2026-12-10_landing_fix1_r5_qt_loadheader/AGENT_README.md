# run r5_qt_loadheader (agent FIX1, 2026-12-10): 0x00BDE290 CLocalDetailCacheMap::CQuadTreeElement::LoadHeader respelled to the PDB

**Lands after r4_ldcm_open** (its header is the r4 header plus one opt-in; evidence/HEADER_DIFF_vs_r4.txt is add-only).
**Needs at landing:** rows/00bde290.cpp and tests/00bde290_test.cpp at the row's paths; HEADERS/engine/CLocalDetailCacheMap.h; SELF_SYMBOLS 1 line
(symbol respelled CMemoryDataInputStream& -> CDataInputStream&, leaf_given now the full symbol). TABLE_CHANGES: none. The binding for the
new spelling (target 00bde290) is r4's add. No catalog, descriptive, relabel, T3 or tracker move. Base: wt_BEH69 = main c9feb40cdc + r4.

## Change (2 grades)
- Name: Ego_r.pdb 0x00A8FDF0 and FableWin.pdb 0x02E38960 both spell ?LoadHeader@CQuadTreeElement@CLocalDetailCacheMap@@QAEXAAVCDataInputStream@@@Z.
- Grade 1 respelled the parameter in the row's local models: RELOCATION_MATCH ns, but strict HEADER_POLICY (SHARED_HEADER_AVAILABLE
  for CDataInputStream, C3DBoundingSphere, CLocalDetailCacheMap). Grade 2 ported the row onto the shared headers. The body is unchanged
  except the local is the PDB CQuadTreeElement::CFileHeader. It is RELOCATION_MATCH PASS in ns and strict, with no WARN.
- Header: new opt-in FABLE_RETAIL_CLOCALDETAILCACHEMAP_QUADTREE_FILEHEADER inside r4's SUBOBJECTS CQuadTreeElement. It adds the nested
  CFileHeader (Ego_r.pdb CLocalDetailCacheMap::CQuadTreeElement::CFileHeader, 0x2C bytes, layout from struct_layouts_egor.tsv) and a size
  assert. Its ctor is implicit (the PDB ??0CFileHeader@CQuadTreeElement@CLocalDetailCacheMap@@QAE@XZ is the compiler's, the sphere's zeroing).
- Test: the HEAD test re-implemented the function instead of including the row. The new test includes the row source and drives it with
  a raw element buffer and a raw stream (retail offsets).

## NOT done: rebinding 0x00BDE390 (the coordinator asked for it)
The landed row 0x00BDE390 LoadStaticContents models CQuadTreeElement at global scope. It therefore emits
?LoadHeader@CQuadTreeElement@@QAEXAAVCMemoryDataInputStream@@@Z, and reloc_bindings carries that symbol -> 00bde290 (binder 00bde390).
Deleting the binding would break 0x00BDE390's reloc check. Rebinding it to the PDB spelling needs that row re-authored with
CQuadTreeElement nested in CLocalDetailCacheMap. Its own leaf is misscoped too: the PDB has
?LoadStaticContents@CQuadTreeElement@CLocalDetailCacheMap@@QAE_NPAVCEngineStaticMapFileBlockManager@@ABVCObjectTypeCollectionPalette@2@@Z.
That re-author also respells its other callees (ctor 0x00BDDF30, UnloadStaticContents 0x00BDE020, CObjectCacheGroupCollection::LoadHeader
0x00BDE190, the CObjectCacheGroupCollection vtable). It is a separate run (DEBT.tsv).

## Inferred
- Ego_r.pdb names CLocalDetailCacheMap::CQuadTreeElement::CFileHeader in its type records. The 44-byte member list is picked from
  struct_layouts_egor.tsv's merged CFileHeader rows by member names: the BoundingSphere-first layout whose fields mirror CQuadTreeElement's.
  The bytes confirm the order (row RELOCATION_MATCH).
- HEAD strict was not graded.
- The header was rebased on r4's revised (no-ctor) header; HEADER_DIFF_vs_r4 has 0 lines removed.
