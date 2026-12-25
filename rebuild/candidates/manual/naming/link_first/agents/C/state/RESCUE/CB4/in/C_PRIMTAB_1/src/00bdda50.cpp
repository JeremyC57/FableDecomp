// Leaf: ?RemoveObjectCollections@CQuadTreeElement@CLocalDetailCacheMap@@QAEXXZ
// CLocalDetailCacheMap::CQuadTreeElement::RemoveObjectCollections() -- delete every object-cache group collection chained from ObjectCacheGroupCollections, leaving the chain empty
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BDDA50, length 44 bytes.
// Callees: CObjectCacheGroupCollection's deleting destructor (virtual slot 0, with 1).
// Identity: FableWin.pdb names ?RemoveObjectCollections@CQuadTreeElement@CLocalDetailCacheMap@@QAEXXZ; the body sits in
// the CLocalDetailCacheMap translation unit (0x00BDDxxx-0x00BDE1xx) and is called by UnloadStaticContents (0x00BDE020).
// Layout: PDB CQuadTreeElement (76 bytes, retail-identical: UnloadStaticContents reads FileBlockPos +0x34 and the
// flag byte +0x48): ObjectCacheGroupCollections +0x04, the collection's Next at +0x04.
// Shape: the head is tested once on entry, the rotated loop re-reads it, loads Next BEFORE delete's own null test,
// deletes through the vtable and stores Next back (tested through eax).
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

void CLocalDetailCacheMap::CQuadTreeElement::RemoveObjectCollections()
{
    while (ObjectCacheGroupCollections) {
        CObjectCacheGroupCollection* next = ObjectCacheGroupCollections->Next;
        delete ObjectCacheGroupCollections;
        ObjectCacheGroupCollections = next;
    }
}
