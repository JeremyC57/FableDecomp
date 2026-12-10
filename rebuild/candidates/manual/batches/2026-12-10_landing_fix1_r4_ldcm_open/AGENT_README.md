# run r4_ldcm_open (agent FIX1, 2026-12-10): 0x00BDF010 CLocalDetailCacheMap::OpenStaticMap DIFFER(150v186) -> RELOCATION_MATCH PASS

**Needs at landing:** rows/00bdf010.cpp and tests/00bdf010_test.cpp at the row's existing paths; HEADERS/engine/CLocalDetailCacheMap.h
(add-only, default-off opt-in FABLE_RETAIL_CLOCALDETAILCACHEMAP_SUBOBJECTS; ppid 15/15 includers unchanged, control differs);
CATALOG_CHANGES 1 (CompilerFlags '/O2 /Oy /W3 /GS'); TABLE_CHANGES 1 add (witness 00bdf010); SELF_SYMBOLS 1 status line; NAME_FIXES 1
(0x00BDE290 spelling). No relabel, descriptive line, T3 pull or tracker move. Base: wt_BEH69 = main c9feb40cdc.

## C++ spelling (8 grades; revised 2026-12-10 after hand-back: no CFileHeader constructor)
`FileBlockManager = block_manager; CFileHeader header; header.DataSize = 0; header.DataFilePos = 0; header.HasQuadTree = false;
stream.Read(&header, sizeof(header)); stream.SetPosition(header.DataFilePos);
QuadTree.LoadHeader(stream); CollectionTypePalette.Load(stream);`
- Retail is /GS (cookie load at +3). VC7.1 /GS only guards a frame that holds a byte array: the Ego_r.pdb
  CLocalDetailCacheMap::CFileHeader {long DataFilePos; long DataSize; bool HasQuadTree; uchar Pad[3];} (12 bytes) gives it.
  The scoped name is in Ego_r.pdb's type records (CLocalDetailCacheMap::CFileHeader beside the CQuadTreeElement /
  CObjectCacheGroupCollection / CEngineLandscapePatch ones); struct_layouts_egor.tsv merges the four CFileHeader layouts, and this is the
  one with HasQuadTree.
- Retail stores DataSize (+4) before DataFilePos (+0) and never writes Pad. First version: a user ctor with those body assignments
  (an init list stores +0 first: DIFFER(186v186)). Revised: neither PDB has ??0CFileHeader@CLocalDetailCacheMap@@, while FableWin.pdb
  (debug) lists the sibling CFileHeader ctors (CEngineLandscapePatch 0x02DFBCD0, CQuadTreeElement) and does list OpenStaticMap
  (0x02E3B150). So CFileHeader has no constructor, and the three zero stores are in OpenStaticMap's body. That form also matches
  (RELOCATION_MATCH, ns + st). The store order is the body's, so the order is evidence for the body, not for a ctor.

## Header (HEADERS/engine/CLocalDetailCacheMap.h, evidence/HEADER_DIFF.txt: 0 lines removed)
Under FABLE_RETAIL_CLOCALDETAILCACHEMAP_SUBOBJECTS: nested CFileHeader (POD, no ctor); CQuadTreeElement defined in the class (the same PDB layout as the
QUADTREE opt-in's out-of-class definition, which is skipped when SUBOBJECTS is on) plus LoadHeader; CObjectTypeCollectionPalette
{ Load; CArray<const CLocalDetailObjectCollectionType*> Entries; }; QuadTree and CollectionTypePalette typed (byte arrays in #else).
The nested classes sit in `#pragma pack(push, 8)`: the enclosing pack(1) would make CQuadTreeElement 73 bytes. Size asserts for the
three nested classes; the existing offsetof asserts hold. The includer defines FABLE_RETAIL_CMOVABLERESOURCE and FABLE_RETAIL_C3DVECTOR
(as 0x00BDDF30 does) and includes stlport/fable_containers.h first.

## Not clean / inferred
- candidates/local_detail_cache_compiled.h: still included by candidates/landscape_map_open_compiled.h, so keep it.
- NAME_FIXES: 0x00BDE290's self symbol and binding spell the parameter CMemoryDataInputStream&; both PDBs say CDataInputStream&.
- The test drives the row with a raw stand-in stream (vptr slot 1 = SetPosition, retail field offsets) and a raw map buffer, and defines
  ReadWithSrcChunkOverflow, LoadHeader and Load as recorders.
