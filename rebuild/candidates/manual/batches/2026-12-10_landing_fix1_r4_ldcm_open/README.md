# Landing fix1_r4 (2026-12-10, account A, agent FIX1): 0x00BDF010 CLocalDetailCacheMap::OpenStaticMap, now byte-exact

The row was in the landed catalog but never byte-matched (DIFFER(150v186); full scan 2026-12-09). Now RELOCATION_MATCH PASS, non-strict and
strict; purity genuine; pk_all no NEQ (2 inline NOADDR).
- Header: engine/CLocalDetailCacheMap.h, add-only, new default-off opt-in FABLE_RETAIL_CLOCALDETAILCACHEMAP_SUBOBJECTS (Ego_r.pdb nested
  CFileHeader {DataFilePos, DataSize, HasQuadTree, Pad[3]}, CQuadTreeElement with LoadHeader, CObjectTypeCollectionPalette {Load; Entries};
  QuadTree / CollectionTypePalette typed, byte arrays kept in #else). ppid over a full copy of the include tree: PPID.txt.
- Catalog: 00bdf010 CompilerFlags '/O2 /Oy /W3 /GS' (retail has the cookie: 0x0139C8A8 load at +3, __security_check_cookie at the tail).
- Table (witness 00bdf010): add ?LoadHeader@CQuadTreeElement@CLocalDetailCacheMap@@QAEXAAVCDataInputStream@@@Z at 00bde290.
- NAME_FIXES (not applied here; follow-up): row 0x00BDE290's self symbol and the binding from 0x00BDE390 spell the parameter
  CMemoryDataInputStream&; Ego_r 0x00A8FDF0 and FableWin 0x02E38960 both spell it CDataInputStream&. Until that row is respelled the address
  carries both spellings in reloc_bindings.tsv.
- Tracker: 00bde290 split_unknown -> split_fixable (the PDB spelling is bound beside the landed CMemoryDataInputStream one until fix1_r5).
