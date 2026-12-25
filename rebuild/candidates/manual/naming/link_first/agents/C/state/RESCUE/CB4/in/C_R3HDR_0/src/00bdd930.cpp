// CLocalDetailCacheMap::CObjectCacheGroupCollection::RenderUpdate(const CEngineCamera& camera, float a, float b, unsigned long c, float d) -- when bit 0 of the byte at +0x36 is set, render-updates every group of the chain at +0x20 (next at +0xc) with the five arguments
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BDD930, length 66 bytes (80 with padding).
// Leaf: ?RenderUpdate@CObjectCacheGroupCollection@CLocalDetailCacheMap@@QAEXABVCEngineCamera@@MMKM@Z
// Callees: CObjectTypeCollection::RenderUpdate(const CEngineCamera&, float, float, unsigned long, float) @ 0x00BDD860 (on each group). Shape: the flag test
// precedes any register save; the three last arguments are hoisted into ebx/ebp/edi once the chain is known non-empty, the first two are re-read from their
// slots each iteration (the floats are forwarded as dwords); `ret 14h` pops the five arguments.
class CEngineCamera;
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CLOCALDETAILCACHEMAP_SUBOBJECTS
#define FABLE_RETAIL_CLOCALDETAILCACHEMAP_LOADSTATICCONTENTS
#define FABLE_RETAIL_CLOCALDETAILCACHEMAP_OBJECTTYPECOLLECTION
#define FABLE_RETAIL_CLOCALDETAILCACHEMAP_RENDERUPDATE
#include "stlport/fable_containers.h"
#include "engine/CLocalDetailCacheMap.h"
void CLocalDetailCacheMap::CObjectCacheGroupCollection::RenderUpdate(const CEngineCamera& camera, float a, float b, unsigned long c, float d)
{
    if (RenderUpdateNeeded) {
        for (CObjectTypeCollection* collection = ObjectTypeCollections; collection; collection = collection->Next)
            collection->RenderUpdate(camera, a, b, c, d);
    }
}
