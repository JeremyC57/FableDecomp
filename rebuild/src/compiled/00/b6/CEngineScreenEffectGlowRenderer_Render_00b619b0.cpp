// CEngineScreenEffectGlowRenderer::Render(const CEngineComponentRenderParams&) -- when enabled: take the values of the environment theme (if used), capture the back buffer, apply the glow, show the glow texture in debug mode, then finish with the dynamic textures
// Leaf: ?Render@CEngineScreenEffectGlowRenderer@@UAEXABVCEngineComponentRenderParams@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B619B0, length 64 bytes; virtual (RTTI class table, Ego_r.pdb).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_VT_CENGINESCREENEFFECTGLOWRENDERER
#define FABLE_RETAIL_CENGINESCREENEFFECTGLOWRENDERER_APPLYGLOW
#define FABLE_RETAIL_CENGINESCREENEFFECTGLOWRENDERER_CAPTUREBACKBUFFER
#define FABLE_RETAIL_CENGINESCREENEFFECTGLOWRENDERER_FINISHWITHDYNAMICTEXTURES
#define FABLE_RETAIL_CENGINESCREENEFFECTGLOWRENDERER_SETVALUESFROMENVIRONMENTTHEME_DECL
#define FABLE_RETAIL_CENGINESCREENEFFECTGLOWRENDERER_SHOWGLOWTEXTURE_DECL
#include "engine/CEngineScreenEffectGlowRenderer.h"

void CEngineScreenEffectGlowRenderer::Render(const CEngineComponentRenderParams&)
{
    if (PeekRenderEnabled()) {
        if (UseEnvironmentTheme)
            SetValuesFromEnvironmentTheme();
        CaptureBackBuffer();
        ApplyGlow();
        if (ShowDebug)
            ShowGlowTexture();
        FinishWithDynamicTextures();
    }
}
