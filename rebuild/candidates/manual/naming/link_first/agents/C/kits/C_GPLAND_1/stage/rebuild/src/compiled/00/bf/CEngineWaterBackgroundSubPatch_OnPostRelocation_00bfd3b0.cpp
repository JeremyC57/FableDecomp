// Leaf: ?OnPostRelocation@CEngineWaterBackgroundSubPatch@@QAEXXZ
// CEngineWaterBackgroundSubPatch::OnPostRelocation() -- after this sub-patch moved, re-register it as the owner of every landscape-memory buffer it holds: the four bridge index/vertex buffer pairs, then the main index and vertex buffers
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BFD3B0, length 106 bytes (+ int3 padding).
// Callees: CEngineLandscapeMemoryManager::SetVirtualBlockMovableResource(block, resource) @ 0x00BD9AB0 (engine global @ 0x01436EA8 -> +0x6b0),
// as in the landed CLandscapeLayerMesh::OnPostRelocation @ 0x00BFDD70.
// Layout: engine/CEngineWaterBackgroundSubPatch.h -- IndexBuffer +0x08, VertexBuffer +0x0c, BridgeIndexBuffers[4] +0x10,
// BridgeVertexBuffers[4] +0x20.
// Shape: the manager is read once into a local (ebx); the bridge loop is rotated into a `dec ebp ; jne` count with one
// pointer walking the vertex array (`[edi-10h]` reaches the index array); each buffer is null-tested before its call.
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER_GPLANDSCAPERENDERER   // NEngineInternal::GPLandscapeRenderer, 0x01436EA8
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_WATER_OCCLUSION_ORIGINAL_CHAIN_PASS22   // the CMovableResource base
#define FABLE_RETAIL_CENGINEWATERBACKGROUNDSUBPATCH_ONPOSTRELOCATION
#include "engine/CEngineWaterBackgroundSubPatch.h"

#define FABLE_RETAIL_CENGINELANDSCAPEMEMORYMANAGER
#define FABLE_RETAIL_CENGINELANDSCAPEMEMORYMANAGER_SETVIRTUALBLOCKMOVABLERESOURCE
#include "engine/CEngineLandscapeMemoryManager.h"
#include "engine/CEngineLandscapeRenderer.h"        // MemoryManager +0x6b0 (Ego_r.pdb CEngineLandscapeRenderer)

void CEngineWaterBackgroundSubPatch::OnPostRelocation()
{
    CEngineLandscapeMemoryManager* memory = NEngineInternal::GPLandscapeRenderer->MemoryManager;
    for (long i = 0; i < 4; ++i) {
        if (BridgeIndexBuffers[i])
            memory->SetVirtualBlockMovableResource(BridgeIndexBuffers[i], this);
        if (BridgeVertexBuffers[i])
            memory->SetVirtualBlockMovableResource(BridgeVertexBuffers[i], this);
    }
    if (IndexBuffer)
        memory->SetVirtualBlockMovableResource(IndexBuffer, this);
    if (VertexBuffer)
        memory->SetVirtualBlockMovableResource(VertexBuffer, this);
}