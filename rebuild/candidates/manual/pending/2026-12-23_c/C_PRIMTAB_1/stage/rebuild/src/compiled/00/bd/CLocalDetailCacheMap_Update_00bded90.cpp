// CLocalDetailCacheMap::Update(double time) -- with LockedFromMemoryRelocation (+0) raised, the quad tree at +0xc is updated (CQuadTreeElement::Update 0x00BDEBF0 with (FileBlockManager +4, CollectionTypePalette +0x64, time)); when the file-block manager exists its unused blocks are deleted (DeleteUnusedBlocks 0x00BE04F0); the lock is dropped and the update's result returned
// Leaf: ?Update@CLocalDetailCacheMap@@QAE_NN@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BDED90, length 64 bytes.
// Identity: Ego_r.pdb / FableWin.pdb ?Update@CLocalDetailCacheMap@@QAE_NN@Z; class and members: engine/CLocalDetailCacheMap.h (retail sizes, CollectionTypePalette +0x64).
// Callees: CQuadTreeElement::Update @ 0x00BDEBF0, CEngineStaticMapFileBlockManager::DeleteUnusedBlocks @ 0x00BE04F0. Shape: the double re-pushed through
//   the FPU, the result kept in bl across the second call, `ret 8`.
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CLOCALDETAILCACHEMAP_SUBOBJECTS
#define FABLE_RETAIL_CLOCALDETAILCACHEMAP_LOADSTATICCONTENTS
#define FABLE_RETAIL_CLOCALDETAILCACHEMAP_UPDATE
#define FABLE_RETAIL_CENGINESTATICMAPFILEBLOCKMANAGER_DELETEUNUSEDBLOCKS
#include "stlport/fable_containers.h"
#include "engine/CEngineStaticMapFileBlockManager.h"
#include "engine/CLocalDetailCacheMap.h"

bool CLocalDetailCacheMap::Update(double time)
{
    LockedFromMemoryRelocation = true;
    bool updated = QuadTree.Update(FileBlockManager, CollectionTypePalette, time);
    if (FileBlockManager)
        FileBlockManager->DeleteUnusedBlocks();
    LockedFromMemoryRelocation = false;
    return updated;
}
