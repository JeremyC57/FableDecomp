// Leaf: ?OnPostRelocation@CQuadTreeElement@CLocalDetailCacheMap@@QAEXXZ
// CLocalDetailCacheMap::CQuadTreeElement::OnPostRelocation() -- after this element moved, re-register it as the owner of its four child elements and of every object-cache group collection in its chain with the engine's landscape memory manager
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BDDCB0, length 85 bytes.
// Callees: CEngineLandscapeMemoryManager::SetVirtualBlockMovableResource(block, resource) @ 0x00BD9AB0 (an empty `ret 8` in retail) through
// the engine global @ 0x01436EA8 -> +0x6b0 (as in the landed CLocalDetailPrimitiveMeshZSpriteBatch::OnPostRelocation).
// Identity: FableWin.pdb names ?OnPostRelocation@CQuadTreeElement@CLocalDetailCacheMap@@QAEXXZ.
// Shape: the manager is read once into ebx (a named local); the four children are a counted loop (ebp = 4, esi
// walks &Children[i]) with a null test; the collection chain is a for loop over Next (aligned loop heads).
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_CLOCALDETAILCACHEMAP_SUBOBJECTS
#define FABLE_RETAIL_CLOCALDETAILCACHEMAP_LOADSTATICCONTENTS
#define FABLE_RETAIL_CLOCALDETAILCACHEMAP_OBJECTTYPECOLLECTION
#define FABLE_RETAIL_CLOCALDETAILCACHEMAP_ONPOSTRELOCATION
#include "engine/CLocalDetailCacheMap.h"
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER_GPLANDSCAPERENDERER   // NEngineInternal::GPLandscapeRenderer, 0x01436EA8
#define FABLE_RETAIL_CENGINELANDSCAPEMEMORYMANAGER
#define FABLE_RETAIL_CENGINELANDSCAPEMEMORYMANAGER_SETVIRTUALBLOCKMOVABLERESOURCE
#include "engine/CEngineLandscapeMemoryManager.h"
#include "engine/CEngineLandscapeRenderer.h"        // MemoryManager +0x6b0 (Ego_r.pdb CEngineLandscapeRenderer)

void CLocalDetailCacheMap::CQuadTreeElement::OnPostRelocation()
{
    CEngineLandscapeMemoryManager* manager = NEngineInternal::GPLandscapeRenderer->MemoryManager;
    for (long i = 0; i < 4; ++i) {
        if (Children[i])
            manager->SetVirtualBlockMovableResource(Children[i], this);
    }
    for (CObjectCacheGroupCollection* collection = ObjectCacheGroupCollections; collection; collection = collection->Next)
        manager->SetVirtualBlockMovableResource(collection, this);
}
