// Flags: 
// CEngine::SetVideoOptions(const CEngineVideoOptions& options) -- apply new video options: copy them (and publish the global
//   pointer), set the display mode (requested settings; then without antialiasing / refresh; then clamped to 1024x768 -- any
//   fallback makes the result false, total failure returns false), then push the vsync, effects quality, hi-res texture memory
//   and mesh detail settings to their subsystems and restore component video memory; the post-device-reset flag is cleared for
//   the duration and set again on every exit after the initialised check.
// Leaf: ?SetVideoOptions@CEngine@@UAE_NABVCEngineVideoOptions@@@Z
// NF95 (part 2, q11381): 0x01436EB0 is NEngineInternal::GPVideoOptions (FableWin.pdb public ?GPVideoOptions@NEngineInternal@@3PBVCEngineVideoOptions@@B,
//   FableWin 0x04AC8094; Ego_r.pdb data order GPLightingManager / GPEngine / GPVideoOptions; CEngine::SetVideoOptions 0x00B24690 stores
//   &VideoOptions there), a pointer to const CEngineVideoOptions (Ego_r.pdb layout, 0x34 bytes).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B24690, 443 bytes (+int3), `ret 4`.
// Callees: CDisplayManager::SetDisplayMode 0x009BFF40 (x3) and 0x009BFF10 (bool !vsync, 1, 1; the manifest's
//   CTCInventoryAbilities::AddLearnedExpression label is propagated), CEngineWeatherRenderer::SetEffectQuality 0x00B50C60,
//   CEngineScreenEffectColourFilter::SetEffectQuality 0x00B5A0B0, CEngineWaterRenderer::SetEffectQuality (slot 13 of its vtable),
//   CEngineResourceManager::ResizeHiresTextureMemory 0x00B3B4F0, CEnginePrimitiveRenderer::SetDrawDistanceQuality
//   0x00B32010 (the manifest's `Catch@0040d88c` label is wrong), CEngineLocalDetailGenerator::UpdateLoadingDistanceVideoOptions 0x00B59870,
//   CEnginePrimitiveOcclusionManager::StartNewScene 0x00B2F740 (the manifest's `CXMVPlaybackInfo` ctor label is propagated),
//   CEngine::SmartRestoreComponentVideoMemory 0x00B24500.
// Shape: the bool result lives in the dead `options` argument slot; the SmartRestore failure is `result = false` falling into
//   the shared exit (an early `return false` there puts the display-mode failure block out of line); the effects definition is
//   re-indexed from `this` for each of the three users, the texture/mesh definitions are read through the global engine.
#define FABLE_RETAIL_CENGINEVIDEOOPTIONSDEF_PASS22_FIELDS
#define FABLE_RETAIL_CSURFACE
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CPIXELFORMAT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CDISPLAYMANAGER_CREATEDEVICE
#define FABLE_RETAIL_CDISPLAYMANAGER_RESETDEVICE
#define FABLE_RETAIL_CENGINE
#define FABLE_RETAIL_CENGINE_OVERRIDES
#define FABLE_RETAIL_CENGINE_TYPED_MEMBERS
#define FABLE_RETAIL_CENGINE_SMARTRESTORECOMPONENTVIDEOMEMORY
#include "engine/CEngineInterpolationInfo.h"
#include "engine/CEngine.h"
#include "engine/CEngineVideoOptionsDef.h"
#include "engine/CDisplayManager.h"
#define FABLE_RETAIL_CENGINEWEATHERRENDERER_SETEFFECTQUALITY
#include "engine/CEngineWeatherRenderer.h"
#define FABLE_RETAIL_CENGINESCREENEFFECTCOLOURFILTER
#define FABLE_RETAIL_CENGINESCREENEFFECTCOLOURFILTER_MEMBERS
#include "engine/CEngineScreenEffectColourFilter.h"
#define FABLE_RETAIL_CENGINEWATERRENDERER
#define FABLE_RETAIL_PASS22_WATER_ORIGINAL_COMPLETE_OWNER
#include "engine/CEngineWaterRenderer.h"
#define FABLE_RETAIL_CENGINERESOURCEMANAGER
#define FABLE_RETAIL_CENGINERESOURCEMANAGER_RESIZEHIRESTEXTUREMEMORY
#include "engine/CEngineResourceManager.h"
#define FABLE_RETAIL_CENGINELOCALDETAILGENERATOR_UPDATELOADINGDISTANCE
#include "engine/CEngineLocalDetailGenerator.h"
#define FABLE_RETAIL_ENGINE_LOADSCENE_PASS30
#define FABLE_RETAIL_CENGINEPRIMITIVEOCCLUSIONMANAGER
#include "engine/CEnginePrimitiveOcclusionManager.h"                 // 0x00B2F740
#include "engine/NEngineInternal.h"      // 0x01436E58
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERER
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERER_PASS22_DRAWDISTANCE
#include "engine/CEnginePrimitiveRenderer.h"   // ?SetDrawDistanceQuality@CEnginePrimitiveRenderer@@QAEXW4EEngineVideoOptionQuality@@ABVCEngineVideoOptionsDef@@@Z 0x00B32010

namespace NEngineInternal {
extern CDisplayManager* GPDisplayManager;                               // 0x01436E1C ?GPDisplayManager@NEngineInternal@@3PAVCDisplayManager@@A
extern CEngineScreenEffectColourFilter* GPScreenEffectColourFilter;     // 0x01436E40
extern CEngineWeatherRenderer* GPWeatherRenderer;                       // 0x01436E44
extern CEngineWaterRenderer* GPWaterRenderer;                           // 0x01436E54
extern CEnginePrimitiveRenderer* GPPrimitiveRenderer;                   // 0x01436E80
extern CEngineLocalDetailGenerator* GPLocalDetailGenerator;             // 0x01436E88 (raw Ego_r / FableWin / Ego_d PDB publics)
extern CEngine* GPEngine;                                               // 0x01436EA4
extern const CEngineVideoOptions* GPVideoOptions;                       // 0x01436EB0 ?GPVideoOptions@NEngineInternal@@3PBVCEngineVideoOptions@@B
}

bool CEngine::SetVideoOptions(const CEngineVideoOptions& options)
{
    if (!IsInitialised)
        return false;
    EnablePostDeviceReset = false;
    VideoOptions = options;
    NEngineInternal::GPVideoOptions = &VideoOptions;
    bool result = true;
    if (NEngineInternal::GPDisplayManager->SetDisplayMode(options.ScreenResolution, options.BitsPerPixel, options.Antialiasing, options.RefreshRate) != CDisplayManager::CREATE_DEVICE_SUCCESS) {
        result = false;
        if (NEngineInternal::GPDisplayManager->SetDisplayMode(options.ScreenResolution, options.BitsPerPixel, SURFACE_MULTISAMPLE_NONE, 0) == CDisplayManager::CREATE_DEVICE_FAILED) {
            C2DExtentsI resolution = options.ScreenResolution;
            if (resolution.X > 1024)
                resolution.X = 1024;
            if (resolution.Y > 768)
                resolution.Y = 768;
            if (NEngineInternal::GPDisplayManager->SetDisplayMode(resolution, options.BitsPerPixel, SURFACE_MULTISAMPLE_NONE, 0) == CDisplayManager::CREATE_DEVICE_FAILED) {
                EnablePostDeviceReset = true;
                return false;
            }
        }
    }
    NEngineInternal::GPDisplayManager->ChangePresentationInterval(!options.VerticalSync, 1, true);
    NEngineInternal::GPWeatherRenderer->SetEffectQuality(*PEngineVideoOptionsDefs[VideoOptions.EffectsQuality]);
    NEngineInternal::GPScreenEffectColourFilter->SetEffectQuality(*PEngineVideoOptionsDefs[VideoOptions.EffectsQuality]);
    NEngineInternal::GPWaterRenderer->SetEffectQuality(*PEngineVideoOptionsDefs[VideoOptions.EffectsQuality]);
    NEngineInternal::GPResourceManager->ResizeHiresTextureMemory(NEngineInternal::GPEngine->PEngineVideoOptionsDefs[VideoOptions.TextureDetail]->HiresTextureMemory);
    const CEngineVideoOptionsDef& meshDef = *NEngineInternal::GPEngine->PEngineVideoOptionsDefs[VideoOptions.MeshDetail];
    NEngineInternal::GPPrimitiveRenderer->SetDrawDistanceQuality(VideoOptions.MeshDetail, meshDef);
    if (NEngineInternal::GPLocalDetailGenerator)
        NEngineInternal::GPLocalDetailGenerator->UpdateLoadingDistanceVideoOptions(meshDef);
    NEngineInternal::GPPrimitiveOcclusionManager->StartNewScene();
    if (SmartRestoreComponentVideoMemory() != SMART_RESTORE_COMPONENT_VIDEO_MEMORY_SUCCESS)
        result = false;
    EnablePostDeviceReset = true;
    return result;
}
