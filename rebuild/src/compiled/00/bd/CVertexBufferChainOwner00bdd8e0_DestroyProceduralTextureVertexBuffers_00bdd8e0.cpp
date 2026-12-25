// CLocalDetailCacheMap::CObjectTypeCollection::OnPostRelocation() -- after this collection moved in landscape memory, register it again as the owner of every
//   primitive in its chain.
// Leaf: ?OnPostRelocation@CObjectTypeCollection@CLocalDetailCacheMap@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BDD8E0, length 43 bytes (48 with padding).
// Identity: Ego_r.pdb + FableWin.pdb. (1) CObjectCacheGroupCollection::RelocateData 0x00BDDEE0 calls it on the collection it moved; (2) the chain at +8 with the
//   next pointer at +4 is Primitives and CLocalDetailPrimitiveBase::Next. The old label DestroyProceduralTextureVertexBuffers was a propagated one.
// Callee: CEngineLandscapeMemoryManager::SetVirtualBlockMovableResource(block, resource) @ 0x00BD9AB0 (an empty `ret 8` in retail).
// Shape: the manager is read into ebx before the chain's null test (a named local), the loop is bottom-tested with the successor loaded after the call.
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
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DBOUNDINGBOX
#define FABLE_RETAIL_C3DBOUNDINGSPHERE
#define FABLE_RETAIL_LOCAL_DETAIL_RENDER_PASS29
#include "engine/CLocalDetailPrimitiveMeshZSpriteBatch.h"   // CLocalDetailPrimitiveBase: Next +0x04

void CLocalDetailCacheMap::CObjectTypeCollection::OnPostRelocation()
{
    CEngineLandscapeMemoryManager* manager = NEngineInternal::GPLandscapeRenderer->MemoryManager;
    for (CLocalDetailPrimitiveBase* primitive = Primitives; primitive; primitive = primitive->Next)
        manager->SetVirtualBlockMovableResource(primitive, this);
}
