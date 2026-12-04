// Leaf: ?UninitialiseTextures@CEngineShadowRenderer@@AAEXXZ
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
#ifndef _MSC_VER
#include "engine/D3D9StateTypes.h"
#endif
#include "engine/CEngineShadowRenderer.h"

void CEngineShadowRenderer::UninitialiseTextures()
{
    if (TexturesAllocated) {
        RenderTarget.Uninitialise();
        ShadowBufferColourSurface.Uninitialise();
        ShadowBufferDepthSurface.Uninitialise();
        ShadowBufferColourTexture.Uninitialise();
        ShadowBufferTexture.Uninitialise();
        TexturesAllocated=false;
    }
}