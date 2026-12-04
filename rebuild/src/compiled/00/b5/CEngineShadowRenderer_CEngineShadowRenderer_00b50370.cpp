#define FABLE_RETAIL_CSURFACE_COPYFROMMEMORY
#define FABLE_RETAIL_CENGINESHADOWRENDERER_ONRELEASEDEFAULTPOOLRESOURCES
#define FABLE_RETAIL_CENGINESHADOWRENDERER_CTOR_VTABLE
// Leaf: ??0CEngineShadowRenderer@@QAE@XZ
// Retail: 0x00B50370, 406 bytes.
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

static const float SHADOW_PROJECTION_ZBIAS = 0.0001f;
static const float SHADOW_PROJECTION_ZSLOPE_BIAS = 2.0f;
static const float COLOUR_BUFFER_SHADOW_TEXTURE_ZBIAS = -0.001f;
static const float COLOUR_BUFFER_SHADOW_PROJECTION_MIN_W_CLAMP = 0.1f;

CEngineShadowRenderer::CEngineShadowRenderer()
{
    ShadowProjectionZOffset = SHADOW_PROJECTION_ZBIAS;
    ShadowProjectionZSlopeOffset = SHADOW_PROJECTION_ZSLOPE_BIAS;
    ColourBufferShadowTextureZBias = COLOUR_BUFFER_SHADOW_TEXTURE_ZBIAS;
    ColourBufferShadowMinWClamp = COLOUR_BUFFER_SHADOW_PROJECTION_MIN_W_CLAMP;

    TexturesAllocated = false;
    SceneOriginLocked = false;

    SceneData.ShadowFadeStart = 8.0f;
    SceneData.ShadowFadeEnd = 32.0f;

    ForegroundBufferSpan = 8.0f;
    MaxShadowDistance = 32.0f;

    ShadowFadeRatio = 0.5f;
    PerspectiveInterpStart = 0.1f;
    PerspectiveInterpEnd = 0.2f;

    UserVideoOptionShadowBufferSize = 0x400;
    UserVideoOptionShadowDistanceScale = 1.0f;
    RenderingTechnique = SHADOW_RENDERING_TECHNIQUE_NO_SHADOWS;
    PerspectiveShadowsEnabled = true;
    EnableFrustrumDebugDisplay = false;

    ShadowBufferTextureUVScaler.Initialise(1.0f, 1.0f, 1.0f);

    InitialiseTextures();
}