// Leaf: ?PreLayerRender@CEngineShadowRenderer@@UAEXABVCEngineComponentRenderParams@@@Z
#define FABLE_RETAIL_CENGINESHADOWRENDERER_SHADOWBUFFERRENDERSTATECAPTUREBLOCK
#define FABLE_RETAIL_CRENDERSTATECAPTUREBLOCK_CAPTURE_INLINE
#define FABLE_RETAIL_CRENDERSTATEMANAGER_SETDEPTHOFFSET_INLINE
#define FABLE_RETAIL_CRENDERSTATEMANAGER_SETSLOPESCALEDDEPTHOFFSET_INLINE
#define FABLE_RETAIL_CRENDERSTATEMANAGER_OUTLINE_INLINE
#define FABLE_RETAIL_CTEXTURE_EXTENTS_INLINE
#define FABLE_RETAIL_CENGINESHADOWRENDERER_ONRELEASEDEFAULTPOOLRESOURCES
#define FABLE_RETAIL_CENGINESHADOWRENDERER_CTOR_VTABLE
#define FABLE_RETAIL_CENGINECOMPONENT
#define FABLE_RETAIL_CENGINESHADOWRENDERER
#define FABLE_RETAIL_CENGINESHADOWRENDERER_MEMBERS
#define FABLE_RETAIL_CENGINESHADOWRENDERER_INITIALISETEXTURES
#define FABLE_RETAIL_CSHADOWCLIPVOLUME_CTOR
#define FABLE_RETAIL_CRENDERSTATECAPTUREBLOCK_INLINE_CTOR
#define FABLE_RETAIL_C3DBOUNDINGSPHERE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CMATRIX3X4
#define FABLE_RETAIL_SHADOW_BUF_ENUM_PASS27
#define FABLE_RETAIL_CDISPLAYMANAGER
#define FABLE_RETAIL_CDISPLAYMANAGER_RENDERTARGET
#define FABLE_RETAIL_CSYSTEMMANAGER
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_C4DVECTOR
#define FABLE_RETAIL_CSHADERRENDERMANAGER
#define FABLE_RETAIL_CPIXELFORMAT
#include "fable_compiler.h"
#include "engine/C2DBoxF.h"
#include "engine/CRGBColour.h"
#ifndef _MSC_VER
#include "engine/D3D9StateTypes.h"
#endif
#include "engine/CEngineShadowRenderer.h"
#include "engine/CRenderManager.h"
#include "engine/CDisplayManager.h"
#include "engine/CEngineComponentRenderParams.h"
#include "engine/CShaderRenderManager.h"
namespace NEngineInternal { extern CRenderManager* GPRenderManager; }
namespace NEngineInternal { extern CDisplayManager* GPDisplayManager; }
namespace NEngineInternal { extern CShaderRenderManager* GPShaderRenderManager; }
namespace NEngineInternal { extern CEngineShadowRenderer* GPShadowRenderer; }
static FABLE_FORCEINLINE void SetWindowSize(C2DBoxF& window, unsigned long width, unsigned long height)
{
    window.TLX = 0.0f;
    window.TLY = 0.0f;
    window.BRX = (float)width;
    window.BRY = (float)height;
}
void CEngineShadowRenderer::PreLayerRender(const CEngineComponentRenderParams& params)
{
    if (RenderingTechnique != 0 && params.RenderLayer == 2) {
        ShadowBufferRenderStateCaptureBlock.Capture();
        NEngineInternal::GPRenderManager->SetDepthOffset(NEngineInternal::GPShadowRenderer->ShadowProjectionZOffset);
        NEngineInternal::GPRenderManager->SetSlopeScaledDepthOffset(NEngineInternal::GPShadowRenderer->ShadowProjectionZSlopeOffset);
        NEngineInternal::GPDisplayManager->SetRenderTarget(RenderTarget);
        if (RenderingTechnique == 1) {
            CRGBColour white;
            white.R = 0xff;
            white.G = 0xff;
            white.B = 0xff;
            white.A = 0xff;
            NEngineInternal::GPDisplayManager->ClearRenderTarget(white, 1);
            NEngineInternal::GPRenderManager->SetColourWriteEnable(false);
        } else {
            CRGBColour white;
            white.R = 0xff;
            white.G = 0xff;
            white.B = 0xff;
            white.A = 0xff;
            NEngineInternal::GPDisplayManager->ClearRenderTarget(white, 5);
        }
        C2DBoxF window;
        SetWindowSize(window, ShadowBufferTexture.GetWidth(0),
                      ShadowBufferTexture.GetHeight(0));
        NEngineInternal::GPRenderManager->SetAWindow(window);
        NEngineInternal::GPRenderManager->SetAlphaTestEnable(true);
        NEngineInternal::GPRenderManager->SetAlphaRef(0x80);
        CMatrix3x4 identity;
        identity.E43 = 0.0f;
        identity.E42 = 0.0f;
        identity.E41 = 0.0f;
        identity.E32 = 0.0f;
        identity.E31 = 0.0f;
        identity.E23 = 0.0f;
        identity.E21 = 0.0f;
        identity.E13 = 0.0f;
        identity.E12 = 0.0f;
        identity.E33 = 1.0f;
        identity.E22 = 1.0f;
        identity.E11 = 1.0f;
        NEngineInternal::GPShaderRenderManager->SetViewTransform(identity);
        NEngineInternal::GPShaderRenderManager->SetProjectionTransform(SceneData.WorldToShadowBufferMatrixHomogenousScreenSpace);
    }
}