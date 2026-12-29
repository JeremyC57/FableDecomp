// CEngineScreenEffectOutlineGlow::BeginOutlineRendering() -- when the effect is active: open the outline render-state capture block, fetch the three effect textures from the engine texture pool if missing, save the display's current render target and viewport, render into the outline texture's top surface and clear it to transparent black
// Leaf: ?BeginOutlineRendering@CEngineScreenEffectOutlineGlow@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B89A20, length 450 bytes, plain `ret`.
// Callees: texture pool get @ 0x00F36EE0 (engine global @ 0x01436E98 + 0x3190), CRenderTarget(const CSurface&, const
//   CSurface&) @ 0x00A10DC0, CSurface::operator= @ 0x009F2E70, CSurface::Uninitialise @ 0x009F2E20, CBase ctor/dtor
//   @ 0x0099A2D0/0x0099A2E0, CTexture top-surface getter @ 0x009F9E00 (CSurface by value), CRenderTarget::AttachTarget
//   @ 0x00A10E60, CDisplayManager::SetRenderTarget @ 0x009BF160 (global @ 0x01436E1C), CRenderManager2D::ClearRenderTarget @ 0x009D8CF0
//   (GPRenderManager 0x01436E18). CRenderStateManager::StartCaptureBlock is expanded on
//   CRenderStateCaptureBlock::StateManager 0x013CB508.
// Shape: CDisplayManager::GetRenderTarget is expanded: it gives a temporary CRenderTarget made from the two display surfaces, which is
//   assigned member by member to OldRenderTarget and destroyed before the viewport is copied.
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CSURFACE
#define FABLE_RETAIL_CSURFACE_COPYFROMMEMORY
#define FABLE_RETAIL_CSURFACE_ASSIGN
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CTEXTURE_SIZED
#define FABLE_RETAIL_CDISPLAYMANAGER
#define FABLE_RETAIL_CDISPLAYMANAGER_SETRENDERTARGET
#define FABLE_RETAIL_CDISPLAYMANAGER_GETRENDERTARGET
#define FABLE_RETAIL_CDISPLAYMANAGER_GETVIEWPORT
#define FABLE_RETAIL_CRENDERMANAGERCORE
#define FABLE_RETAIL_CRENDERMANAGER2D
#define FABLE_RETAIL_CRENDERSTATECAPTUREBLOCK_CAPTURE_INLINE
#define FABLE_RETAIL_CENGINESCREENEFFECTOUTLINEGLOW
#define FABLE_RETAIL_CENGINESCREENEFFECTOUTLINEGLOW_MEMBERS
#define FABLE_RETAIL_CENGINERESOURCEMANAGER
#define FABLE_RETAIL_CGPUSCRATCHBUFFERTEXTUREMANAGER_FREEMEMORYPAGE
#define FABLE_RETAIL_CGPUSCRATCHBUFFERTEXTUREMANAGER_ENDTEXTUREUSE
#define FABLE_RETAIL_CGPUSCRATCHBUFFERTEXTUREMANAGER_STARTTEXTUREUSE
#include "engine/Direct3D9Types.h"
#include "engine/CSurface.h"
#include "engine/CDisplayManager.h"
#include "engine/CRenderManager.h"
#include "engine/CRGBColour.h"
#include "engine/CEngineScreenEffectOutlineGlow.h"
#include "engine/CEngineResourceManager.h"
#include "engine/CGPUScratchBufferTextureManager.h"

namespace NEngineInternal {
extern CDisplayManager* GPDisplayManager;             // 0x01436E1C
extern CRenderManager* GPRenderManager;               // 0x01436E18
extern CEngineResourceManager* GPResourceManager;     // 0x01436E98
}

void CEngineScreenEffectOutlineGlow::BeginOutlineRendering()
{
    if (PeekRenderEnabled()) {
        OutlineRenderingCaptureBlock.Capture();
        if (!OutlineTexture)
            OutlineTexture = NEngineInternal::GPResourceManager->GetGPUScratchBufferTextureManager().StartTextureUse(OutlineTextureHandle);
        if (!Blur1Texture)
            Blur1Texture = NEngineInternal::GPResourceManager->GetGPUScratchBufferTextureManager().StartTextureUse(Blur1TextureHandle);
        if (!Blur2Texture)
            Blur2Texture = NEngineInternal::GPResourceManager->GetGPUScratchBufferTextureManager().StartTextureUse(Blur2TextureHandle);
        OldRenderTarget = NEngineInternal::GPDisplayManager->GetRenderTarget();
        OldViewport = NEngineInternal::GPDisplayManager->GetViewport();
        CRenderTarget target;
        target.AttachTarget(OutlineTexture->GetSurfaceLevel(0));
        NEngineInternal::GPDisplayManager->SetRenderTarget(target);
        NEngineInternal::GPRenderManager->ClearRenderTarget(CRGBColour(0, 0, 0, 0), 4);
    }
}
