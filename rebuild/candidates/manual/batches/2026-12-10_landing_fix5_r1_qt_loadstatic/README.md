# Landing fix5_r1 (2026-12-10, account A, agent FIX5): 0x00BDE390 CLocalDetailCacheMap::CQuadTreeElement::LoadStaticContents, now clean

The row graded RELOCATION_MATCH only with 5 SHARED_HEADER_AVAILABLE warnings and a RELOC_NAME warning (strict: HEADER_POLICY), on a misscoped
global-scope leaf (full scan 2026-12-09; FIX1 debt). Re-authored nested in CLocalDetailCacheMap on the landed shared header: RELOCATION_MATCH PASS
non-strict and strict, no warnings; new test compiles the row.
- Self respelled to the PDB `?LoadStaticContents@CQuadTreeElement@CLocalDetailCacheMap@@QAE_NPAVCEngineStaticMapFileBlockManager@@ABVCObjectTypeCollectionPalette@2@@Z`.
- Header (add-only, default-off; ppid 17 same, 0 differ): engine/CLocalDetailCacheMap.h FABLE_RETAIL_CLOCALDETAILCACHEMAP_LOADSTATICCONTENTS.
- Table (witness 00bde390): 5 deletes (the global-scope ctor, ??_7CObjectCacheGroupCollection@@6B@, global CObjectCacheGroupCollection::LoadHeader,
  the wrong `?LoadHeader@CQuadTreeElement@@QAEXAAVCMemoryDataInputStream@@@Z` binding, the invented RequestFileBlock binding); 2 adds (nested
  CObjectCacheGroupCollection::LoadHeader -> 00bde190, nested UnloadStaticContents -> 00bde020).
- T3: nf301 0x00BDDF30 closed (its binder 0x00BDE390 now calls the nested PDB ctor).
- Name-fix debt (NAME_FIXES.tsv): caller 0x00BDEBF0 still binds the old global LoadStaticContents spelling; 0x00BDE020 and its callers use
  global-scope UnloadStaticContents spellings.
