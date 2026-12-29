// CEngineScreenEffectOutlineGlow::FinishOutlineRendering() -- when the effect is active: close the outline render-state capture block, restore the display's previous render target and viewport, uninitialise the saved target, and if the effect was switched off meanwhile release the outline texture to the engine's texture pool
// Leaf: ?FinishOutlineRendering@CEngineScreenEffectOutlineGlow@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B89140, length 110 bytes (+ int3 padding).
// Callees: CRenderStateManager::RestoreCaptureBlock @ 0x00A05840 (CRenderStateCaptureBlock::StateManager 0x013CB508), CDisplayManager::SetRenderTarget
// @ 0x009BF160 and SetViewport @ 0x009BEF80 (global @ 0x01436E1C), CRenderTarget::Uninitialise @ 0x00A10E30, the texture
// pool release @ 0x00F36F00 (engine global @ 0x01436E98 + 0x3190).
// Shape: as the landed CEngineScreenEffectDisplacementRenderer::FinishDisplacementRendering @ 0x00B869A0: the render
// target address stays in edi for the uninitialise call, RenderEnabled is re-read after it; the capture block is
// closed by clearing its Open byte before the manager call; the release pushes the handle before forming the pool.
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CSURFACE
#define FABLE_RETAIL_CSURFACE_COPYFROMMEMORY
#define FABLE_RETAIL_CSURFACE_ASSIGN
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CDISPLAYMANAGER
#define FABLE_RETAIL_CDISPLAYMANAGER_SETRENDERTARGET
#define FABLE_RETAIL_CDISPLAYMANAGER_SETVIEWPORT
#define FABLE_RETAIL_CRENDERSTATECAPTUREBLOCK_INLINE
#define FABLE_RETAIL_CRENDERSTATECAPTUREBLOCK_RESTORE_OPEN_FIRST
#define FABLE_RETAIL_CENGINESCREENEFFECTOUTLINEGLOW
#define FABLE_RETAIL_CENGINESCREENEFFECTOUTLINEGLOW_MEMBERS
#define FABLE_RETAIL_CENGINERESOURCEMANAGER
#define FABLE_RETAIL_CGPUSCRATCHBUFFERTEXTUREMANAGER_FREEMEMORYPAGE
#define FABLE_RETAIL_CGPUSCRATCHBUFFERTEXTUREMANAGER_ENDTEXTUREUSE
#define FABLE_RETAIL_CGPUSCRATCHBUFFERTEXTUREMANAGER_STARTTEXTUREUSE
#include "engine/Direct3D9Types.h"
#include "engine/CSurface.h"
#include "engine/CDisplayManager.h"
#include "engine/CEngineScreenEffectOutlineGlow.h"
#include "engine/CEngineResourceManager.h"
#include "engine/CGPUScratchBufferTextureManager.h"

namespace NEngineInternal {
extern CDisplayManager* GPDisplayManager;             // 0x01436E1C
extern CEngineResourceManager* GPResourceManager;     // 0x01436E98
}

void CEngineScreenEffectOutlineGlow::FinishOutlineRendering()
{
    if (PeekRenderEnabled()) {
        OutlineRenderingCaptureBlock.Restore();
        NEngineInternal::GPDisplayManager->SetRenderTarget(OldRenderTarget);
        NEngineInternal::GPDisplayManager->SetViewport(OldViewport);
        OldRenderTarget.Uninitialise();
        if (!PeekRenderEnabled()) {
            NEngineInternal::GPResourceManager->GetGPUScratchBufferTextureManager().EndTextureUse(OutlineTextureHandle);
            OutlineTexture = 0;
        }
    }
}
