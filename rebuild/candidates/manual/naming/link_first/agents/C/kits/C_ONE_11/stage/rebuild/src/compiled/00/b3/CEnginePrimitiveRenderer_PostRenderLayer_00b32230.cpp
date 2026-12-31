// Leaf: ?PostRenderLayer@CEnginePrimitiveRenderer@@QAEXXZ
// CEnginePrimitiveRenderer::PostRenderLayer -- after a render layer: no occlusion layer, normalise-normals off, point lights off, world transform reset, then the shader enables that PreRenderLayer kept
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B32230, length 208 bytes. Ego_r.pdb / FableWin.pdb names; the classes are those of PreRenderLayer 0x00B32AD0.
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERER
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERER_PRERENDERLAYER
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERER_POSTRENDERLAYER_ONE
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERERSHAREDDATA_RENDERSETTINGS
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERERSHAREDDATA_SILHOUETTES
#define FABLE_RETAIL_CENGINECOMPONENT
#define FABLE_RETAIL_CSHADERRENDERMANAGER_GETSHADERSENABLED_INLINE
#define FABLE_RETAIL_CENGINELIGHTINGMANAGER
#define FABLE_RETAIL_CENGINELIGHTINGMANAGER_MEMBERS
#define FABLE_RETAIL_CENGINELIGHTINGMANAGER_ENABLEFOG
#define FABLE_RETAIL_CRENDERSTATEMANAGER_OUTLINE_INLINE
#define FABLE_RETAIL_CRENDERMANAGERCORE_FORCEINLINE_HELPERS
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CSURFACE
#define FABLE_RETAIL_C4DVECTOR
#define FABLE_RETAIL_CMATRIX3X4
#define FABLE_RETAIL_CRENDERSTATEMANAGER_SETNORMALIZENORMALS_INLINE
#include "engine/CEngineLightingManager.h"
#include "engine/CRenderManager.h"
#include "engine/CShaderRenderManager.h"
#include "engine/CEnginePrimitiveRenderer.h"
namespace NEngineInternal { extern CRenderManager* GPRenderManager; }              // 0x01436E18
namespace NEngineInternal { extern CShaderRenderManager* GPShaderRenderManager; }  // 0x01436E14
namespace NEngineInternal { extern CEngineLightingManager* GPLightingManager; }    // 0x01436E9C

void CEnginePrimitiveRenderer::PostRenderLayer()
{
    CurrentOcclusionLayer = OCCLUSION_LAYER_NONE;
    NEngineInternal::GPRenderManager->SetNormalizeNormals(false);
    NEngineInternal::GPLightingManager->DisablePointLights();
    ResetWorldTransform();
    NEngineInternal::GPShaderRenderManager->SetPixelShadersEnable(OldPixelShadersEnable, 0);
    NEngineInternal::GPShaderRenderManager->SetVertexShadersEnable(OldVertexShadersEnable, 0);
}
