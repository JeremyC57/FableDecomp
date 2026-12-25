// CLocalDetailCacheMap::CQuadTreeElement::~CQuadTreeElement() -- cancel a pending file-block load through the owner map's block manager, free the object-collection chain and delete the four children, then fall into the CMovableResource base
// Leaf: ??1CQuadTreeElement@CLocalDetailCacheMap@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BDDFB0, length 101 bytes (padded to 112).
// Callees: CEngineStaticMapFileBlockManager::ReleaseRequest(long) @ 0x00BE0400 on Map->+4, RemoveObjectCollections
// @ 0x00BDDA50 (landed, called out of line here), the children's deleting destructors (slot 0 with 1).
// Vtables: 0x012A7DF0 (CQuadTreeElement) on entry, 0x0129B860 (CMovableResource, RTTI) restored by the inline empty base dtor.
// Callers: 0x00BDED87 (`jmp`, the deleting-dtor tail) and 0x00BDFA13.
// Layout: PDB CLocalDetailCacheMap::CQuadTreeElement (76 bytes); the map's file-block manager pointer at +4.
// Shape: the Loading test is scheduled before the vtable store; the four child deletes are written out (no nulling, no
// loop counter: retail has four separate null-tested deletes).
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

inline void __fastcall CLocalDetailCacheMap::CQuadTreeElement::operator delete(void* p, CMovableResource* owner) { NEngineInternal::GPLandscapeRenderer->MemoryManager->FreeVirtual(p); }
inline void __fastcall CLocalDetailCacheMap::CQuadTreeElement::operator delete(void* p) { operator delete(p, (CMovableResource*)0); }   // both PDBs / FableWin.pdb; expanded in the deleting destructor

CLocalDetailCacheMap::CQuadTreeElement::~CQuadTreeElement()
{
    if (Loading) {
        Map->FileBlockManager->ReleaseRequest(FileBlockPos);
        Loading = false;
    }
    RemoveObjectCollections();
    delete Children[0];
    delete Children[1];
    delete Children[2];
    delete Children[3];
}
