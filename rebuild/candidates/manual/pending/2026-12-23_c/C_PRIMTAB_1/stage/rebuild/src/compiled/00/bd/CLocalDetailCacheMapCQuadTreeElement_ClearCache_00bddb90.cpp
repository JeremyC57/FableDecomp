// CLocalDetailCacheMap::CQuadTreeElement::ClearCache(CEngineStaticMapFileBlockManager* block_manager) -- cancel a pending file-block load, delete the four children and the object-collection chain, then clear HasDynamicAreasFlag and StaticContentsLoaded
// Leaf: ?ClearCache@CQuadTreeElement@CLocalDetailCacheMap@@QAEXPAVCEngineStaticMapFileBlockManager@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BDDB90, length 102 bytes (padded to 112), `ret 4`.
// Identity: Ego_r.pdb / FableWin.pdb (0x02E3A530) ?ClearCache@CQuadTreeElement@CLocalDetailCacheMap@@QAEXPAVCEngineStaticMapFileBlockManager@@@Z (Ego_r 0x00A8F1D0, 0x70
//   bytes), the PDB member just before Clear (0x00A8F240, 0x80 bytes = the fuller reset 0x00BDDC00); retail sizes and order agree.
// Callees: CEngineStaticMapFileBlockManager::ReleaseRequest(long) @ 0x00BE0400; the children's and collections' deleting
//   destructors (virtual slot 0 with 1). Called by 0x00BDF0D0.
// Layout: engine/CLocalDetailCacheMap.h (Ego_r.pdb / FableWin.pdb nested class, 76 bytes).
// Shape: Loading is `test byte [+48h],8` / `and byte [+48h],0F7h`; the children are the counted delete-and-null loop
//   (ebx = 4); the collection chain is the RemoveObjectCollections loop (0x00BDDA50) expanded inline; the two trailing bit-field
//   clears merge into one `and byte [+48h],0FAh`.
// Thin row: the function stands in the unit of 0x00BDDA50; no code of its own here.
#include "../src/compiled/00/bd/CLocalDetailCacheMapCQuadTreeElement_RemoveObjectCollections_00bdda50.cpp"
