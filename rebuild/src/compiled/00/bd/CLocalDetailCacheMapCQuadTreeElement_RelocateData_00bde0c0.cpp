// CLocalDetailCacheMap::CQuadTreeElement::RelocateData(long blockType, void* oldBase, void* newBase, long size) -- a block owned by this quad-tree element was moved: a child element is re-based and re-registered, an object-cache group collection is re-based, relinked and has its type collections re-registered
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BDE0C0, length 155 bytes (160 with int3 padding).
// Leaf: ?RelocateData@CQuadTreeElement@CLocalDetailCacheMap@@UAEXJPAX0J@Z
// Callees: CQuadTreeElement::OnPostRelocation() @ 0x00BDDCB0 (landed, on the moved child), the landscape memory
// manager's SetVirtualBlockMovableResource(void* block, CMovableResource* resource) @ 0x00BD9AB0 through the engine global
// 0x01436EA8 (+0x6b0), as in the landed OnPostRelocation bodies.
// Name: vtable 0x012A7DF0 slot 1; FableWin.pdb ?RelocateData@CQuadTreeElement@CLocalDetailCacheMap@@UAEXJPAX0J@Z
// (void; long, void*, void*, long: `ret 0x10`, the first and last arguments unused).
// Layout: Ego_r.pdb CQuadTreeElement (as the landed OnPostRelocation 0x00BDDCB0): ObjectCacheGroupCollections +4
// (chained through +4), Children[4] +8; a group collection's ObjectTypeCollections at +0x20 (chained through +0xc).
// Shape: the four children are an index loop (`cmp oldBase,[eax]`, the slot re-read by index when found) whose hit
// re-bases the slot in place and calls the child's OnPostRelocation; then the sibling-style walk of the group
// chain with a trailing `prev`, the in-place re-base, the relink, and the group's inline OnPostRelocation
// (manager read into ebx after the chain's null test is scheduled, a bottom-tested loop over the type
// collections passing the group as owner). The in-place integer re-base helper is the one of 0x00BDDDE0/0x00BDDEE0.
// CMovableResource (engine/CMovableResource.h: the vptr word only; its virtuals are slot 0 the destructor, slot 1
// RelocateData, slot 2 CanRelocateData) is the base of the element and of the group collections.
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

template <class T> inline void RelocatePointer(T*& p, void* oldBase, void* newBase)
{
    if (p)
        p = (T*)((long)p + ((long)newBase - (long)oldBase));
}

inline void CLocalDetailCacheMap::CObjectCacheGroupCollection::OnPostRelocation()   // Ego_r.pdb + FableWin.pdb; expanded here
{
    CEngineLandscapeMemoryManager* manager = NEngineInternal::GPLandscapeRenderer->MemoryManager;
    for (CObjectTypeCollection* collection = ObjectTypeCollections; collection; collection = collection->Next)
        manager->SetVirtualBlockMovableResource(collection, this);
}

void CLocalDetailCacheMap::CQuadTreeElement::RelocateData(long blockType, void* oldBase, void* newBase, long size)
{
    for (long i = 0; i < 4; ++i) {
        if (oldBase == Children[i]) {
            RelocatePointer(Children[i], oldBase, newBase);
            Children[i]->OnPostRelocation();
            return;
        }
    }
    CObjectCacheGroupCollection* prev = 0;
    for (CObjectCacheGroupCollection* p = ObjectCacheGroupCollections; p; p = p->Next) {
        if (p == oldBase) {
            RelocatePointer(p, oldBase, newBase);
            if (prev)
                prev->Next = p;
            else
                ObjectCacheGroupCollections = p;
            p->OnPostRelocation();
            return;
        }
        prev = p;
    }
}