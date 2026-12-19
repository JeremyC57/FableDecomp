// CLocalDetailCacheMap::CQuadTreeElement::Clear(CEngineStaticMapFileBlockManager* block_manager) -- the fuller reset: cancel a pending load, delete the children and the collection chain, clear three state bits and forget the file-block position, size and offset
// Leaf: ?Clear@CQuadTreeElement@CLocalDetailCacheMap@@QAEXPAVCEngineStaticMapFileBlockManager@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BDDC00, length 127 bytes, `ret 4`.
// Identity: Ego_r.pdb / FableWin.pdb (0x02E3A600) ?Clear@CQuadTreeElement@CLocalDetailCacheMap@@QAEXPAVCEngineStaticMapFileBlockManager@@@Z (Ego_r 0x00A8F240, 0x80 bytes),
//   the PDB member right after ClearCache (0x00A8F1D0, 0x70 bytes = 0x00BDDB90); the one caller is CLocalDetailCacheMap::CloseStaticMap
//   (0x00BDDD50), on the map's QuadTree with its file-block manager.
// Callees: CEngineStaticMapFileBlockManager::ReleaseRequest(long) @ 0x00BE0400; the children's and collections' deleting
//   destructors (virtual slot 0 with 1).
// Layout: engine/CLocalDetailCacheMap.h (Ego_r.pdb / FableWin.pdb nested class, 76 bytes).
// Shape: as 0x00BDDB90; the three bit-field clears (written after the zero stores) merge into one `and al,0F8h`
//   that VC7.1 hoists above the three zero stores; written first, the byte store lands before them.
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CLOCALDETAILCACHEMAP_SUBOBJECTS
#define FABLE_RETAIL_CLOCALDETAILCACHEMAP_LOADSTATICCONTENTS
#define FABLE_RETAIL_CLOCALDETAILCACHEMAP_CLEARCACHE
#define FABLE_RETAIL_CENGINESTATICMAPFILEBLOCKMANAGER_RELEASEREQUEST
#include "stlport/fable_containers.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CLocalDetailCacheMap.h"
#include "engine/CEngineStaticMapFileBlockManager.h"

inline void CLocalDetailCacheMap::CQuadTreeElement::RemoveObjectCollections()   // out of line at 0x00BDDA50; expanded here
{
    while (ObjectCacheGroupCollections) {
        CObjectCacheGroupCollection* next = ObjectCacheGroupCollections->Next;
        delete ObjectCacheGroupCollections;
        ObjectCacheGroupCollections = next;
    }
}

void CLocalDetailCacheMap::CQuadTreeElement::Clear(CEngineStaticMapFileBlockManager* block_manager)
{
    if (Loading) {
        block_manager->ReleaseRequest(FileBlockPos);
        Loading = false;
    }
    for (long i = 0; i < 4; ++i) {
        delete Children[i];
        Children[i] = 0;
    }
    RemoveObjectCollections();
    FileBlockPos = 0;
    FileBlockSize = 0;
    OffsetIntoFileBlock = 0;
    HasDynamicAreasFlag = false;
    RenderUpdateNeeded = false;
    StaticContentsLoaded = false;
}
