// CLocalDetailCacheMap::Render(const CEngineCamera& camera, float lod_distance) -- render-update the quad tree when its root needs it
// Leaf: ?Render@CLocalDetailCacheMap@@QAEXABVCEngineCamera@@M@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BDDD70, length 29 bytes.
// Callee: CLocalDetailCacheMap::CQuadTreeElement::RenderUpdate(float, const CEngineCamera&, unsigned long) 0x00BDDA80.
// Name: Ego_r.pdb and FableWin.pdb. The test is FableWin.pdb's CQuadTreeElement::NeedsRenderUpdate(), expanded: bit 1 of the element's flags (+0x54 here).
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CLOCALDETAILCACHEMAP_SUBOBJECTS
#define FABLE_RETAIL_CLOCALDETAILCACHEMAP_RENDERUPDATE
#include "stlport/fable_containers.h"
#include "engine/CLocalDetailCacheMap.h"

void CLocalDetailCacheMap::Render(const CEngineCamera& camera, float lod_distance)
{
    if (QuadTree.NeedsRenderUpdate())
        QuadTree.RenderUpdate(lod_distance, camera, 0);
}
