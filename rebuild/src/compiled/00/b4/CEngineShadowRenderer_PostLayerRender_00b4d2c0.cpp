// Leaf: ?PostLayerRender@CEngineShadowRenderer@@UAEXABVCEngineComponentRenderParams@@@Z
#define FABLE_RETAIL_CRENDERMANAGER2D_DRAW2DTEXTUREBOX
#define FABLE_RETAIL_CRENDERSTATECAPTUREBLOCK_INLINE
#define FABLE_RETAIL_CRENDERSTATECAPTUREBLOCK_RESTORE_OPEN_FIRST
#define FABLE_RETAIL_CENGINESHADOWRENDERER_SHADOWBUFFERRENDERSTATECAPTUREBLOCK
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CSYSTEMMANAGER
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CPIXELFORMAT
#define FABLE_RETAIL_CDISPLAYMANAGER
#define FABLE_RETAIL_CDISPLAYMANAGER_BACKSCREEN
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_CENGINECAMERA
#define FABLE_RETAIL_CENGINECAMERA_REFRESHD3DTRANSFORMS
#include "fable_compiler.h"
#include "engine/CRenderManager.h"
#include "engine/CDisplayManager.h"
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

#include "engine/CEngineCamera.h"
#include "engine/CTexture.h"
#include "engine/C2DBoxF.h"
#include "engine/CRGBColour.h"
#include "engine/CEngineComponentRenderParams.h"
namespace NEngineInternal { extern CRenderManager* GPRenderManager; }            // 0x01436E18
namespace NEngineInternal { extern CDisplayManager* GPDisplayManager; }          // 0x01436E1C
namespace NEngineInternal { extern CEngineCamera* GPCamera; }                    // 0x01436EA0
extern bool gShowShadowBuffer; //01437800
void CEngineShadowRenderer::PostLayerRender(const CEngineComponentRenderParams& params) {
 if(RenderingTechnique && params.RenderLayer==2){
  NEngineInternal::GPDisplayManager->SetRenderTargetAsBackScreen();NEngineInternal::GPCamera->RefreshD3DTransforms();ShadowBufferRenderStateCaptureBlock.Restore();
 }
 if(gShowShadowBuffer){
  NEngineInternal::GPRenderManager->Draw2DTexture(C2DBoxF(1000,1000,20000,20000),CRGBColour(255,255,255,255),ShadowBufferColourTexture,0);
 }
}