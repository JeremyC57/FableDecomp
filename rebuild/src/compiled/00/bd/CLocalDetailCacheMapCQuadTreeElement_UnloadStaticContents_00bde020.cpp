// Leaf: ?UnloadStaticContents@CQuadTreeElement@CLocalDetailCacheMap@@QAEXPAVCEngineStaticMapFileBlockManager@@@Z
// CLocalDetailCacheMap::CQuadTreeElement::UnloadStaticContents(CEngineStaticMapFileBlockManager*) -- cancel a pending file-block load (ReleaseRequest on FileBlockPos, clear Loading); if the static contents are loaded, delete the object collections and the four children and clear StaticContentsLoaded
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BDE020, length 87 bytes.
// Callees: CEngineStaticMapFileBlockManager::ReleaseRequest(long) @ 0x00BE0400, RemoveObjectCollections @ 0x00BDDA50,
// CQuadTreeElement's deleting destructor (virtual slot 0, with 1) for each child.
// Identity: Ego_r.pdb and FableWin.pdb name ?UnloadStaticContents@CQuadTreeElement@CLocalDetailCacheMap@@QAEXPAVCEngineStaticMapFileBlockManager@@@Z;
// the landed CLocalDetailCacheMap::OnMapVisibilityChanged (0x00BDE160) calls it with the map's file-block manager.
// Layout: PDB bool bitfields at +0x48 (HasDynamicAreasFlag bit 0, RenderUpdateNeeded 1, StaticContentsLoaded 2,
// Loading 3), FileBlockPos +0x34, Children[4] +0x08.
// Shape: `test byte [+48h],8` / `and byte [+48h],0F7h` for Loading; the children are a counted loop (ebx = 4) that
// deletes through the vtable (null-tested) and zeroes each slot; StaticContentsLoaded is cleared through al.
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

void CLocalDetailCacheMap::CQuadTreeElement::UnloadStaticContents(CEngineStaticMapFileBlockManager* block_manager)
{
    if (Loading) {
        block_manager->ReleaseRequest(FileBlockPos);
        Loading = false;
    }
    if (StaticContentsLoaded) {
        RemoveObjectCollections();
        for (long i = 0; i < 4; ++i) {
            delete Children[i];
            Children[i] = 0;
        }
        StaticContentsLoaded = false;
    }
}