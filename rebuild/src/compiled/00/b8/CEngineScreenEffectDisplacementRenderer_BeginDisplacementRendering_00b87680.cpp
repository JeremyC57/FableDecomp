// CEngineScreenEffectDisplacementRenderer::BeginDisplacementRendering() -- when the effect is active: fetch the displacement texture from the engine texture pool if missing, save the display's current render target and viewport, render into the displacement texture's top surface (cleared once to the neutral offset colour) and switch off the writes to the red channel (ColourWriteEnable = 0xE); false when inactive
// Leaf: ?BeginDisplacementRendering@CEngineScreenEffectDisplacementRenderer@@QAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B87680, length 496 bytes (body 0x1e6), plain `ret`.
// Callees: as the landed sibling BeginOutlineRendering 0x00B89A20 (texture pool get 0x00F36EE0, CRenderTarget ctor
//   0x00A10DC0, CSurface::operator=/Uninitialise 0x009F2E70/0x009F2E20, CBaseClass 0x0099A2D0/0x0099A2E0, top surface
//   0x009F9E00, AttachTarget 0x00A10E60, SetRenderTarget 0x009BF160, CRenderManager2D::ClearRenderTarget 0x009D8CF0 on GPRenderManager 0x01436E18).
// Shape: as BeginOutlineRendering (the temporary of CDisplayManager::GetRenderTarget); the clear colour is CRGBColour(0xff, ClearY, ClearX, 0); the
//   colour write mask 0xE (green, blue, alpha) goes through the inline CRenderStateManager::SetColourWriteEnable.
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
#define FABLE_RETAIL_CRENDERSTATEMANAGER_COLOURWRITE4
#define FABLE_RETAIL_CENGINESCREENEFFECTDISPLACEMENTRENDERER
#define FABLE_RETAIL_CENGINESCREENEFFECTDISPLACEMENTRENDERER_MEMBERS
#define FABLE_RETAIL_CENGINESCREENEFFECTDISPLACEMENTRENDERER_OLDRENDERTARGET
#define FABLE_RETAIL_PASS31_DISPLACEMENT_TYPED_VIEWPORT
#define FABLE_RETAIL_CENGINESCREENEFFECTDISPLACEMENTRENDERER_BEGINDISPLACEMENTRENDERING
#define FABLE_RETAIL_CENGINERESOURCEMANAGER
#define FABLE_RETAIL_CGPUSCRATCHBUFFERTEXTUREMANAGER_FREEMEMORYPAGE
#define FABLE_RETAIL_CGPUSCRATCHBUFFERTEXTUREMANAGER_ENDTEXTUREUSE
#define FABLE_RETAIL_CGPUSCRATCHBUFFERTEXTUREMANAGER_STARTTEXTUREUSE
#include "engine/Direct3D9Types.h"
#include "engine/CSurface.h"
#include "engine/CDisplayManager.h"
#include "engine/CRenderManager.h"
#include "engine/CRGBColour.h"
#include "engine/CEngineScreenEffectDisplacementRenderer.h"
#include "engine/CEngineResourceManager.h"
#include "engine/CGPUScratchBufferTextureManager.h"

namespace NEngineInternal {
extern CDisplayManager* GPDisplayManager;             // 0x01436E1C
extern CRenderManager* GPRenderManager;               // 0x01436E18
extern CEngineResourceManager* GPResourceManager;     // 0x01436E98
}

bool CEngineScreenEffectDisplacementRenderer::BeginDisplacementRendering()
{
    if (!PeekRenderEnabled())
        return false;
    if (!DisplacementTexture)
        DisplacementTexture = NEngineInternal::GPResourceManager->GetGPUScratchBufferTextureManager().StartTextureUse(DisplacementTextureHandle);
    OldRenderTarget = NEngineInternal::GPDisplayManager->GetRenderTarget();
    OldViewport = NEngineInternal::GPDisplayManager->GetViewport();
    CRenderTarget target;
    target.AttachTarget(DisplacementTexture->GetSurfaceLevel(0));
    NEngineInternal::GPDisplayManager->SetRenderTarget(target);
    if (!HasContent) {
        NEngineInternal::GPRenderManager->ClearRenderTarget(CRGBColour(0xff, (unsigned char)ClearY, (unsigned char)ClearX, 0), 4);
        HasContent = true;
    }
    NEngineInternal::GPRenderManager->SetColourWriteEnable(false, true, true, true);
    return true;
}
