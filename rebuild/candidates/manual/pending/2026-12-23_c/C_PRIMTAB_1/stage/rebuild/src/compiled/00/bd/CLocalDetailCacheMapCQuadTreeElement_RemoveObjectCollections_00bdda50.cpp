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
// Unit: also ClearCache 0x00BDDB90 and Clear 0x00BDDC00, thin rows of this file, in the order of Fable.exe. All three stand in Engine_Local_Detail_Cache.obj; VC7.1 expands this plain function in the two later ones.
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

void CLocalDetailCacheMap::CQuadTreeElement::RemoveObjectCollections()
{
    while (ObjectCacheGroupCollections) {
        CObjectCacheGroupCollection* next = ObjectCacheGroupCollections->Next;
        delete ObjectCacheGroupCollections;
        ObjectCacheGroupCollections = next;
    }
}

void CLocalDetailCacheMap::CQuadTreeElement::ClearCache(CEngineStaticMapFileBlockManager* block_manager)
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
    HasDynamicAreasFlag = false;
    StaticContentsLoaded = false;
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
