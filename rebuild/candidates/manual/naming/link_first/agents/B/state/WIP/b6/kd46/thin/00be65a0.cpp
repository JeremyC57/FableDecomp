// CLandscapeBackgroundPatch::RelocateData(long reason, void* oldBase, void* newBase, long size) -- the landscape memory manager moved one of this patch's blocks from oldBase to newBase: find the pointer that held it (water sub-patch, then per edge the bridge index/vertex buffers and the edge strip's arrays, then the texture, the unshared index buffer and the vertex buffer), rebase it and notify relocated sub-patches and index buffers
// Leaf: ?RelocateData@CLandscapeBackgroundPatch@@UAEXJPAX0J@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BE65A0, length 332 bytes, `ret 10h`
//   (`?RelocateData@CLandscapeBackgroundPatch@@UAEXJPAX0J@Z`, arguments 1 and 4 unused).
// Callees: CEngineWaterBackgroundSubPatch::OnPostRelocation @ 0x00BFD3B0, CPatchTesselationEdgeStrip::RelocateData(void*,
//   void*) @ 0x00BFC590, CIndexBuffer's relocation notification @ 0x00AC1F60 (all on the rebased / strip pointer).
// Layout: engine/CLandscapeBackgroundPatch.h (EdgeStrips[4] +0x08, Texture +0xB8,
//   IndexBuffer +0xBC, VertexBuffer +0xC0, BridgeIndexBuffers +0xC4, BridgeVertexBuffers +0xD4, WaterSubPatch +0xF4,
//   SharedIndexBuffer +0x119); the method is attached through a derived shell as in the landed sibling
//   CEngineWaterBackgroundSubPatch::RelocateData 0x00BFD5D0 (whose RelocatePointer helper this reuses).
// Shape: every arm returns on its own; the strip pointer and the bridge-vertex pointer are stepped per edge (the strip
//   pointer lives in the dead oldBase argument slot).
// Naming (2026-12-22, kit B_DELDTOR_3): ?RelocateData@CLandscapeBackgroundPatch@@UAEXJPAX0J@Z (Ego_r.pdb + FableWin.pdb), on the shared class; slot of the retail class table 0x012A803C.
#define FABLE_RETAIL_CENGINELANDSCAPEMEMORYMANAGER
#define FABLE_RETAIL_CINDEXBUFFER
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER_GPLANDSCAPERENDERER
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_SUB_NODE_BASE
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_SUB_NODE_BASE_PASS22_ISPATCH
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_SUB_NODE_BASE_SLOTS_5_TO_8
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_PATCH
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_PATCH_VIRTUALS
#define FABLE_RETAIL_CPATCHTESSELATIONEDGESTRIP_RELOCATEDATA
#include "engine/CEngineLandscapeMemoryManager.h"
#include "engine/CEngineLandscapeRenderer.h"
#include "engine/CIndexBuffer.h"
#include "engine/CLandscapeBackgroundPatch.h"
class CEngineWaterBackgroundSubPatch { public:
    void OnPostRelocation();                       // 0x00BFD3B0
};

template <class T> inline void RelocatePointer(T*& p, void* oldBase, void* newBase)
{
    if (p)
        p = (T*)((char*)p - (char*)oldBase + (long)newBase);
}

void CLandscapeBackgroundPatch::RelocateData(long reason, void* oldBase, void* newBase, long size)
{
    if (WaterSubPatch == oldBase) {
        RelocatePointer(WaterSubPatch, oldBase, newBase);
        WaterSubPatch->OnPostRelocation();
        return;
    }
    for (long i = 0; i < 4; ++i) {
        if (oldBase == BridgeIndexBuffers[i]) {
            RelocatePointer(BridgeIndexBuffers[i], oldBase, newBase);
            BridgeIndexBuffers[i]->OnPostRelocation();
            return;
        }
        if (oldBase == BridgeVertexBuffers[i]) {
            RelocatePointer(BridgeVertexBuffers[i], oldBase, newBase);
            return;
        }
        if (EdgeStrips[i].RelocateData(oldBase, newBase))
            return;
    }
    if (oldBase == Texture) {
        RelocatePointer(Texture, oldBase, newBase);
        return;
    }
    if (oldBase == IndexBuffer && !SharedIndexBuffer) {
        RelocatePointer(IndexBuffer, oldBase, newBase);
        IndexBuffer->OnPostRelocation();
        return;
    }
    if (oldBase == VertexBuffer)
        RelocatePointer(VertexBuffer, oldBase, newBase);
}