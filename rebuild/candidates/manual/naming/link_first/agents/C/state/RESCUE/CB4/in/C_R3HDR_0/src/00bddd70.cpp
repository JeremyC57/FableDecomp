// CLocalDetailCacheMap::Render(const CEngineCamera& camera, float lodDistance) -- renders the quad tree when its root needs a render update
// Leaf: ?Render@CLocalDetailCacheMap@@QAEXABVCEngineCamera@@M@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BDDD70, oracle length 29 bytes.
// Grade: landed -- byte-exact (MATCH/RELOCATION_MATCH) and behaviour PASS under the Linux lane
//        (Wine + DDK 13.10.4035 cl.exe, 2026-10-13); the lander's winning pragma, if any, heads the file.
//
// Retail bytes:  test byte ptr [ecx+54h],2 ; je R ; mov eax,[esp+4] ; mov edx,[esp+8] ; push 0 ; push eax ; push edx ; add ecx,0Ch ; call CQuadTreeElement::RenderUpdate ; R: ret 8
// Names (2026-12-24): this function and its callee 0x00BDDA80 have the signatures of both PDBs; the flag test (+0x54, bit 1) is the
// inline CQuadTreeElement::NeedsRenderUpdate of FableWin.pdb. The classes come from engine/CLocalDetailCacheMap.h.
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_C3DVECTOR
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_CLOCALDETAILCACHEMAP_QUADTREE
#define FABLE_RETAIL_CLOCALDETAILCACHEMAP_SUBOBJECTS
#define FABLE_RETAIL_CLOCALDETAILCACHEMAP_RENDERUPDATE
#include "engine/CLocalDetailCacheMap.h"

void CLocalDetailCacheMap::Render(const CEngineCamera& camera, float lodDistance)
{
    if (QuadTree.NeedsRenderUpdate())
        QuadTree.RenderUpdate(lodDistance, camera, 0);
}
