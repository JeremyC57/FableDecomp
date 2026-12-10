# Landing fix1_r5 (2026-12-10, account A, agent FIX1): 0x00BDE290 respelled to the PDB parameter type

Follow-up to fix1_r4's NAME_FIXES. Row 0x00BDE290 is respelled from `...AAVCMemoryDataInputStream@@@Z` to the spelling both PDBs give,
`?LoadHeader@CQuadTreeElement@CLocalDetailCacheMap@@QAEXAAVCDataInputStream@@@Z` (Ego_r 0x00A8FDF0, FableWin 0x02E38960). The row is ported onto
the shared headers; RELOCATION_MATCH PASS non-strict and strict, 0 WARN. Its new test includes the row source (the HEAD test re-implemented it).
- Header: engine/CLocalDetailCacheMap.h, add-only on top of fix1_r4, new default-off opt-in FABLE_RETAIL_CLOCALDETAILCACHEMAP_QUADTREE_FILEHEADER
  (the nested PDB CQuadTreeElement::CFileHeader, 0x2C bytes, with a size assert). ppid over a full copy of the include tree: PPID.txt.
- Table: none here; fix1_r4's add already binds the PDB spelling to 00bde290.
- Debt (not done): 0x00BDE390 still models CQuadTreeElement at global scope and binds `?LoadHeader@CQuadTreeElement@@QAEXAAVCMemoryDataInputStream@@@Z`
  to 00bde290, and its own leaf is misscoped (PDB `?LoadStaticContents@CQuadTreeElement@CLocalDetailCacheMap@@...`). Re-authoring it nested in
  CLocalDetailCacheMap (with the ctor, UnloadStaticContents, CObjectCacheGroupCollection::LoadHeader and vtable symbols) is a separate run.
