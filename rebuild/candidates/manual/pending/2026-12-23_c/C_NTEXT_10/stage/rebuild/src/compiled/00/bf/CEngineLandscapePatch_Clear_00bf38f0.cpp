// CEngineLandscapePatch::Clear() -- releases every layer mesh's foreground vertex buffer, deletes its child object, frees its vertex block through the landscape memory manager, releases its counted resource and deletes its second owned object
// Leaf: ?Clear@CEngineLandscapePatch@@QAEXXZ
// Water patch: WaterPatch (+0x14) is deleted by the inline CEngineWaterRenderer::DeleteForegroundPatch(CWaterPatchMesh**) of engine/CEngineWaterRenderer.h inside the `if`,
//   as in the landed 0x00BF3B60: through the pointer VC7.1 keeps the null test of delete (`mov ecx,eax ; test ecx,ecx`) that a direct `delete WaterPatch` folds.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BF38F0, length 132 bytes (144 with padding).
// Callees: CLandscapeLayerMesh::DeleteForegroundVertexBuffer @ 0x00BFDD40 (landed; manifest "CLandscapeBackgroundPatch::ClearTextures"),
// the owned objects' virtual scalar deleting destructors (vtable slot 0, `push 1`),
// CEngineLandscapeMemoryManager::FreeVirtual @ 0x00BD9B90 (the manager at engine 0x01436EA8 -> +0x6B0),
// CBankFileAsyncData::DiscardAsyncData @ 0x009D68A0 on the counted pointer at +0x40 (`lea ecx,[esi+40h]`).
// Shape: the 1-bit flags of the byte at +0x3C (TexturesLoaded, HasForegroundVB, ForegroundCanDraw; the three stores become one `and`): when HasForegroundVB is set, the chain of
// layer meshes hung at +8 (LayerMeshList, linked through Next +0x3C) is cleared and the state reset; the state is
// reset again after the first mesh at +8 is deleted. `delete` on a known non-null member drops VC's own null
// test. The patch is CEngineLandscapePatch of engine/CEngineLandscapeMap.h.
// Name-fix pass (2026-11-12, NF29): the engine global 0x01436EA8 is g_pLandscapeRenderer (descriptive, CEngineLandscapeRenderer*, MemoryManager
//   +0x6B0: engine/CEngineLandscapeRenderer.h), the spelling of the landed landscape rows; was SEngine_01436ea8 / g_pEngine_01436ea8.
// NF272 (2026-11-22): the chain element is CLandscapeLayerMesh (was the stand-in `struct CTextureOwner` binding 0x00BFDD40 as
//   ?ClearBlock@CTextureOwner@@QAEXXZ): the patch's +0x08 is CEngineLandscapePatch::LayerMeshList and the chain link +0x3C is
//   CLandscapeLayerMesh::Next (Ego_r layouts); 0x00BFDD40 is
//   ?DeleteForegroundVertexBuffer@CLandscapeLayerMesh@@QAEXXZ (Ego_r.pdb 00a49360 + FableWin.pdb 02ddde80; frees +0x38 ForegroundVertexBuffer).
//   It stays local: engine/CLandscapeLayerMesh.h is a flat record without the virtual destructor and without DeleteForegroundVertexBuffer.
//   Modelled in the landed siblings' shape (0x00BFDE20 / 0x00BFDD70) on the shared retail CMovableResource base; deleted through its virtual destructor (slot 0, Ego_r / FableWin ??1CLandscapeLayerMesh@@UAE@XZ).
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER_GPLANDSCAPERENDERER   // NEngineInternal::GPLandscapeRenderer, 0x01436EA8
#define FABLE_RETAIL_CENGINELANDSCAPEMEMORYMANAGER
#define FABLE_RETAIL_CBANKFILEASYNCDATA_WATER
#define FABLE_RETAIL_CWATERPATCHMESH
#define FABLE_RETAIL_CENGINEWATERRENDERER_FOREGROUNDPATCH_INLINE
#define FABLE_RETAIL_CWATERPATCHMESH_CREATEFROMSTREAM
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_PATCH_CLEAR_PASS33
#include "engine/CDataInputStream.h"
#include "engine/CMovableResource.h"
#include "engine/CBankFileAsyncData.h"
#include "engine/CCountedPointer.h"
#include "engine/CEngineLandscapeRenderer.h"        // MemoryManager +0x6b0 (Ego_r.pdb CEngineLandscapeRenderer)
#include "engine/CEngineLandscapeMemoryManager.h"
#include "engine/CWaterPatchMesh.h"
#include "engine/CEngineWaterRenderer.h"
#include "engine/CEngineLandscapeMap.h"             // CEngineLandscapePatch

class CLandscapeLayerMesh : public CMovableResource { public:    // vtable 0x012A835C (the chain element, 0x54 bytes)
    virtual ~CLandscapeLayerMesh();                // vtable slot 0
    unsigned char        _pad04[0x38];
    CLandscapeLayerMesh* Next;                     // +0x3C
    void DeleteForegroundVertexBuffer();           // 0x00BFDD40
};

namespace NEngineInternal { extern CEngineWaterRenderer* GPWaterRenderer; }   // Ego_r.pdb / FableWin.pdb

void CEngineLandscapePatch::Clear()
{
    if (HasForegroundVB) {
        for (CLandscapeLayerMesh* mesh = LayerMeshList; mesh; mesh = mesh->Next)
            mesh->DeleteForegroundVertexBuffer();
        TexturesLoaded = false;
        HasForegroundVB = false;
        ForegroundCanDraw = false;
    }
    if (LayerMeshList) {
        delete LayerMeshList;
        LayerMeshList = 0;
        TexturesLoaded = false;
        HasForegroundVB = false;
        ForegroundCanDraw = false;
    }
    if (FastAccessTextureIDs) {
        NEngineInternal::GPLandscapeRenderer->MemoryManager->FreeVirtual(FastAccessTextureIDs);
        FastAccessTextureIDs = 0;
    }
    CBankFileAsyncData::DiscardAsyncData(LoadingPatch);
    if (WaterPatch)
        NEngineInternal::GPWaterRenderer->DeleteForegroundPatch(&WaterPatch);
}
