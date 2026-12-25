// CWaterPatchMesh::OnPostRelocation() -- after the mesh moved in landscape memory, register it again as the owner of its vertex buffer.
// Leaf: ?OnPostRelocation@CWaterPatchMesh@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BEAA30.
// Identity: Ego_r.pdb + FableWin.pdb ?OnPostRelocation@CWaterPatchMesh@@QAEXXZ. (1) 0x00BF3980 calls it on its water patch mesh; (2) the member read
//   at +0x10 is CWaterPatchMesh::VertexBuffer (engine/CWaterPatchMesh.h); (3) Ego_r lists it directly before CanRelocateData, which is
//   retail 0x00BEAA50. The old name CBankFileAsyncData::ChangeLoadingPriority was a propagated label.
// Callee: CEngineLandscapeMemoryManager::SetVirtualBlockMovableResource(block, resource) 0x00BD9AB0.
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER_GPLANDSCAPERENDERER   // NEngineInternal::GPLandscapeRenderer, 0x01436EA8
#define FABLE_RETAIL_CENGINELANDSCAPEMEMORYMANAGER
#define FABLE_RETAIL_CENGINELANDSCAPEMEMORYMANAGER_SETVIRTUALBLOCKMOVABLERESOURCE
#define FABLE_RETAIL_CWATERPATCHMESH
#include "engine/CEngineLandscapeMemoryManager.h"
#include "engine/CEngineLandscapeRenderer.h"        // MemoryManager +0x6b0 (Ego_r.pdb CEngineLandscapeRenderer)
#include "engine/CWaterPatchMesh.h"

void CWaterPatchMesh::OnPostRelocation()
{
    if (VertexBuffer)
        NEngineInternal::GPLandscapeRenderer->MemoryManager->SetVirtualBlockMovableResource(VertexBuffer, this);
}
