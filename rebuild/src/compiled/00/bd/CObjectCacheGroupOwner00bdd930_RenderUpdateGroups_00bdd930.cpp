// CLocalDetailCacheMap::CObjectCacheGroupCollection::RenderUpdate(const CEngineCamera& camera, float near_distance, float far_distance, unsigned long clip_flags, float lod_distance) -- when a render update is needed (bit 0 of the byte at +0x36), hand the arguments to every object type collection of the group (+0x20, next +0xc)
// Leaf: ?RenderUpdate@CObjectCacheGroupCollection@CLocalDetailCacheMap@@QAEXABVCEngineCamera@@MMKM@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BDD930, length 66 bytes (80 with padding).
// Callee: CLocalDetailCacheMap::CObjectTypeCollection::RenderUpdate 0x00BDD860 (the same parameters). Names: Ego_r.pdb and FableWin.pdb.
// Shape: the flag test precedes any register save; the three last arguments are hoisted into ebx / ebp / edi once the chain is known non-empty, the first
//   two are re-read from their slots each iteration; `ret 14h` pops the five arguments.
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CLOCALDETAILCACHEMAP_SUBOBJECTS
#define FABLE_RETAIL_CLOCALDETAILCACHEMAP_LOADSTATICCONTENTS
#define FABLE_RETAIL_CLOCALDETAILCACHEMAP_OBJECTTYPECOLLECTION
#define FABLE_RETAIL_CLOCALDETAILCACHEMAP_RENDERUPDATE
#include "stlport/fable_containers.h"
#include "engine/CLocalDetailCacheMap.h"

void CLocalDetailCacheMap::CObjectCacheGroupCollection::RenderUpdate(const CEngineCamera& camera, float near_distance, float far_distance,
                                                                     unsigned long clip_flags, float lod_distance)
{
    if (RenderUpdateNeeded) {
        for (CObjectTypeCollection* collection = ObjectTypeCollections; collection; collection = collection->Next)
            collection->RenderUpdate(camera, near_distance, far_distance, clip_flags, lod_distance);
    }
}
