// CLocalDetailCacheMap::CObjectCacheGroupCollection::~CObjectCacheGroupCollection() -- cancel a pending load request through the owning map's file-block manager, delete every object-type collection, then fall into the CMovableResource base
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BDDE80, length 82 bytes. Callees:
// CEngineStaticMapFileBlockManager::ReleaseRequest @ 0x00BE0400, each collection's virtual deleting destructor (slot 0).
// Layout from the PDB (offsets agree with retail here: no containers precede them): CObjectCacheGroupCollection --
// vptr, Next +0x04, BoundingSphere +0x08, MaxFadeDistance +0x18, PrimitiveTypeMask +0x1C, ObjectTypeCollections +0x20,
// Map +0x24, FileBlockPos +0x28, FileBlockSize +0x2C, OffsetIntoFileBlock +0x30, CacheGroupIndex +0x34, bool:1
// RenderUpdateNeeded / Loading in the byte at +0x36, SourceObjectCount +0x38; CObjectTypeCollection -- vptr, Type +0x04,
// Primitives +0x08, Next +0x0C, Map +0x10, SourceObjects +0x14; CLocalDetailPrimitiveBase -- vptr, Next +0x04;
// CLocalDetailCacheMap -- FileBlockManager +0x04. Vtables (rtti-vtables.tsv): 0x012A7DDC CObjectCacheGroupCollection,
// 0x012A7D9C CObjectTypeCollection, 0x0129B860 CMovableResource (the base whose inline empty destructor stores it).
// Shape: the body of UnloadContents (0x00BDD9A0) written out with `Map->FileBlockManager` as the manager of the inline
// ClearLoadRequest (FileBlockPos is loaded before
// the manager chain), the derived vtable stored after the bit-field test, the base vtable at the end.
// Leaf: ??1CObjectCacheGroupCollection@CLocalDetailCacheMap@@UAE@XZ
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CENGINELANDSCAPEMEMORYMANAGER
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER_GPLANDSCAPERENDERER
#define FABLE_RETAIL_CLOCALDETAILCACHEMAP_SUBOBJECTS
#define FABLE_RETAIL_CLOCALDETAILCACHEMAP_LOADSTATICCONTENTS
#define FABLE_RETAIL_CLOCALDETAILCACHEMAP_CLEARCACHE
#define FABLE_RETAIL_CLOCALDETAILCACHEMAP_OBJECTTYPECOLLECTION
#define FABLE_RETAIL_CENGINESTATICMAPFILEBLOCKMANAGER_RELEASEREQUEST
#include "stlport/fable_containers.h"
#include "engine/CEngineLandscapeMemoryManager.h"
#include "engine/CEngineLandscapeRenderer.h"
#include "engine/CEngineStaticMapFileBlockManager.h"
#include "engine/CLocalDetailCacheMap.h"

inline void __fastcall CLocalDetailCacheMap::CObjectCacheGroupCollection::operator delete(void* p, CMovableResource* owner) { NEngineInternal::GPLandscapeRenderer->MemoryManager->FreeVirtual(p); }
inline void __fastcall CLocalDetailCacheMap::CObjectCacheGroupCollection::operator delete(void* p) { operator delete(p, (CMovableResource*)0); }   // both PDBs / FableWin.pdb; expanded in the deleting destructor

CLocalDetailCacheMap::CObjectCacheGroupCollection::~CObjectCacheGroupCollection()
{
    if (Loading) {
        Map->FileBlockManager->ReleaseRequest(FileBlockPos);
        Loading = false;
    }
    while (ObjectTypeCollections) {
        CObjectTypeCollection* next = ObjectTypeCollections->Next;
        delete ObjectTypeCollections;
        ObjectTypeCollections = next;
    }
}
