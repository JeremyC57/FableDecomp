#ifndef FABLE_ENGINE_CENGINECOMPONENTRENDERPARAMS_H
#define FABLE_ENGINE_CENGINECOMPONENTRENDERPARAMS_H
// NEW (chunk 2008, row 0x00B665E0). Ego_r.pdb CEngineComponentRenderParams (class, 12 bytes: Params +0, RenderLayer +4 (EEngineRenderLayer),
// RenderLayerFlags +8 (ERenderRenderLayerFlags)) and CEngineComponentParams (class, 0x80 bytes: FrameInterpolation +0, InterpolationInfo
// +4 (CEngineInterpolationInfo, 0x70), FrameID +0x74, SceneFilterFlags +0x78, OffWorldTickProcessFlag +0x7C). The interpolation info
// and the two enums are kept opaque / as long until a row needs their members (0x00B667C2 reads Params->FrameInterpolation).
#include "rebuild_abi.h"
#ifdef FABLE_RETAIL_CENGINECOMPONENTPARAMS_INTERPOLATIONINFO
#include "engine/CEngineInterpolationInfo.h"
#endif
class CEngineComponentParams {
public:
    float         FrameInterpolation;                                    // +0x00
#ifdef FABLE_RETAIL_CENGINECOMPONENTPARAMS_INTERPOLATIONINFO
    // Opt-in (chunk 2030, row 0x00BEA110): the interpolation info typed (chunk 2011's engine/CEngineInterpolationInfo.h, Ego_r.pdb
    // CEngineInterpolationInfo 0x70); CEngineWaterSettings::UpdateConstants reads BulletTimeCurrent.WFInterpolate at Params +0x3C.
    CEngineInterpolationInfo InterpolationInfo;                          // +0x04
#else
    unsigned char InterpolationInfo[0x70];                               // +0x04 CEngineInterpolationInfo
#endif
    unsigned long FrameID;                                               // +0x74
    unsigned long SceneFilterFlags;                                      // +0x78
    bool          OffWorldTickProcessFlag;                               // +0x7c
};
FABLE_STATIC_ASSERT(sizeof(CEngineComponentParams) == 0x80);
#ifdef FABLE_RETAIL_ENGINE_LOADSCENE_PASS30
class CEngineCamera;
class CEngineComponentLoadNewSceneParams {
public:
    CEngineComponentLoadNewSceneParams(const CEngineComponentParams& params, const CEngineCamera& camera, float progress, unsigned long flags)
        : Params(params), Camera(camera), Progress(progress), Flags(flags) {}
    CEngineComponentParams Params;
    const CEngineCamera& Camera;
    float Progress;
    unsigned long Flags;
};
FABLE_STATIC_ASSERT_AT(1195,sizeof(CEngineComponentLoadNewSceneParams)==140);
#endif
#ifdef FABLE_RETAIL_CENGINECOMPONENTRENDERPARAMS_RENDERLAYER
// Opt-in (wfh2 WH2F, F568-4, row 0x00B33010 CEnginePrimitiveRenderer::Render): RenderLayer typed as Ego_r.pdb's EEngineRenderLayer
// (struct_layouts_egor CEngineComponentRenderParams +4; engine/CEnginePrimitiveEnums.h), so a binder passes it to the PDB
// EEngineRenderLayer parameters (CEngineScene::RenderScene / RenderSceneShadowBuffer / RenderSceneAndCheckVisibility) without a cast.
// Same size and offset (an int-sized enum); no layout change.
#include "engine/CEnginePrimitiveEnums.h"
#endif
class CEngineComponentRenderParams {
public:
    CEngineComponentParams* Params;                                      // +0x00
#ifdef FABLE_RETAIL_CENGINECOMPONENTRENDERPARAMS_RENDERLAYER
    EEngineRenderLayer      RenderLayer;                                 // +0x04
#else
    long                    RenderLayer;                                 // +0x04 EEngineRenderLayer
#endif
    unsigned long           RenderLayerFlags;                            // +0x08 ERenderRenderLayerFlags
};
FABLE_STATIC_ASSERT_AT(32, sizeof(CEngineComponentRenderParams) == 0xc);
#endif
