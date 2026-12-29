// CEngine::SmartRestoreComponentVideoMemory() -- after a device reset: release and restore every engine component's default-pool resources, then re-apply the shadow and effects video options; while any renderer refuses its option, step the shadow quality down (above 1 first), then the effects quality, then the shadow quality again, and retry; reports whether a quality had to drop, or failure
// Leaf: ?SmartRestoreComponentVideoMemory@CEngine@@AAE?AW4ESmartRestoreComponentVideoMemoryResult@1@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B24500, 399 bytes, thiscall `ret`, returns 0 (restored as set), 1 (restored
//   at a lower quality) or 2 (a component failed to restore, or nothing is left to lower).
// Identity (proven): Ego_r.pdb ?SmartRestoreComponentVideoMemory@CEngine@@AAE?AW4ESmartRestoreComponentVideoMemoryResult@1@XZ
//   (private, no arguments, a CEngine-nested result enum; donor 0x009AEC80, 0x1A0 bytes); callers CEngine::SetVideoOptions
//   and CEngine::OnPostDeviceReset (the next Ego_r names). Body: CEngine::EngineComponents (+0x168) slot 11/12
//   (CEngineComponent::OnReleaseDefaultPoolResources / OnRestoreDefaultPoolResources, Ego_r names, RTTI vtable 0x012A2544),
//   VideoOptions.ShadowQuality +0xE8 / EffectsQuality +0xEC, PeekVideoOptionsDef (PEngineVideoOptionsDefs[4] +0x120),
//   CEngineShadowRenderer::ChangeVideoOptionShadowQuality(long, float) 0x00B4FC10 (Ego_r ?ChangeVideoOptionShadowQuality@
//   CEngineShadowRenderer@@QAE_NJM@Z; ShadowBufferSize / ShadowDistanceScale), and SetEffectQuality (vtable slot 13, Ego_r
//   virtual bool (const CEngineVideoOptionsDef&)) on the displacement, glow and radial-blur renderers; the step-down is the
//   inlined CEngine::GetNextLowerQualitySetting (Ego_r, private).
// Globals: GPShadowRenderer 0x01436E60, GPScreenEffectDisplacementRenderer 0x01436E38, GPScreenEffectGlowRenderer 0x01436E34 and
//   GPScreenEffectRadialBlurRenderer 0x01436E30 of NEngineInternal (Ego_r.pdb / FableWin.pdb).
// Shape: `failed` starts false and ORs in each renderer's refusal (retail's first result goes through eax into bl;
//   `bool failed = <first>` builds bl directly, grade 1; one `|` expression promotes to int, grade 2); the result flag is
//   declared before the two qualities (its store comes first).
// Enumerators: type records of Ego_r.pdb and FableWin.pdb.
#define FABLE_RETAIL_CENGINEVIDEOOPTIONSDEF_PASS22_FIELDS
#define FABLE_RETAIL_CENGINE
#define FABLE_RETAIL_CENGINE_OVERRIDES
#define FABLE_RETAIL_CENGINE_TYPED_MEMBERS
#define FABLE_RETAIL_CENGINE_SMARTRESTORECOMPONENTVIDEOMEMORY
#define FABLE_RETAIL_CENGINE_GETNEXTLOWERQUALITYSETTING
#define FABLE_RETAIL_CENGINECOMPONENT
#define FABLE_RETAIL_CENGINESHADOWRENDERER
#define FABLE_RETAIL_CENGINESHADOWRENDERER_MEMBERS
#define FABLE_RETAIL_CENGINESHADOWRENDERER_CHANGEVIDEOOPTIONSHADOWQUALITY
#define FABLE_RETAIL_VT_CENGINESCREENEFFECTDISPLACEMENTRENDERER
#define FABLE_RETAIL_VT_CENGINESCREENEFFECTGLOWRENDERER
#define FABLE_RETAIL_VT_CENGINESCREENEFFECTRADIALBLURRENDERER
#include "engine/EEngineVideoOptionQuality.h"
#include "engine/CEngineInterpolationInfo.h"
#include "engine/CEngine.h"
#include "engine/CEngineVideoOptionsDef.h"
#include "engine/CEngineComponent.h"
#include "engine/CEngineShadowRenderer.h"
#include "engine/CEngineScreenEffectDisplacementRenderer.h"
#include "engine/CEngineScreenEffectGlowRenderer.h"
#include "engine/CEngineScreenEffectRadialBlurRenderer.h"

namespace NEngineInternal {
extern CEngineShadowRenderer* GPShadowRenderer;                                       // 0x01436E60
extern CEngineScreenEffectDisplacementRenderer* GPScreenEffectDisplacementRenderer;   // 0x01436E38
extern CEngineScreenEffectGlowRenderer* GPScreenEffectGlowRenderer;                   // 0x01436E34
extern CEngineScreenEffectRadialBlurRenderer* GPScreenEffectRadialBlurRenderer;       // 0x01436E30
}

// Fable.exe has no copy of it.
inline EEngineVideoOptionQuality CEngine::GetNextLowerQualitySetting(EEngineVideoOptionQuality quality)
{
    switch (quality) {
    case ENGINE_VIDEO_OPTION_QUALITY_NORMAL: return ENGINE_VIDEO_OPTION_QUALITY_LOW;
    case ENGINE_VIDEO_OPTION_QUALITY_HIGHEST: return ENGINE_VIDEO_OPTION_QUALITY_HIGH;
    case ENGINE_VIDEO_OPTION_QUALITY_HIGH: return ENGINE_VIDEO_OPTION_QUALITY_NORMAL;
    }
    return ENGINE_VIDEO_OPTION_QUALITY_LOW;
}

CEngine::ESmartRestoreComponentVideoMemoryResult CEngine::SmartRestoreComponentVideoMemory()
{
    bool qualityLowered = false;
    EEngineVideoOptionQuality shadowQuality = VideoOptions.ShadowQuality;
    EEngineVideoOptionQuality effectsQuality = VideoOptions.EffectsQuality;
    for (;;) {
        CArray<CEngineComponent*>::iterator it;
        for (it = EngineComponents.begin(); it != EngineComponents.end(); ++it)
            (*it)->OnReleaseDefaultPoolResources();
        for (it = EngineComponents.begin(); it != EngineComponents.end(); ++it)
            if (!(*it)->OnRestoreDefaultPoolResources())
                return SMART_RESTORE_COMPONENT_VIDEO_MEMORY_FAILED;
        const CEngineVideoOptionsDef& effectsDef = *PEngineVideoOptionsDefs[effectsQuality];
        const CEngineVideoOptionsDef& shadowDef = *PEngineVideoOptionsDefs[shadowQuality];
        bool failed = false;
        failed |= NEngineInternal::GPShadowRenderer && !NEngineInternal::GPShadowRenderer->ChangeVideoOptionShadowQuality(shadowDef.ShadowBufferSize, shadowDef.ShadowDistanceScale);
        failed |= NEngineInternal::GPScreenEffectDisplacementRenderer && !NEngineInternal::GPScreenEffectDisplacementRenderer->SetEffectQuality(effectsDef);
        failed |= NEngineInternal::GPScreenEffectGlowRenderer && !NEngineInternal::GPScreenEffectGlowRenderer->SetEffectQuality(effectsDef);
        failed |= NEngineInternal::GPScreenEffectRadialBlurRenderer && !NEngineInternal::GPScreenEffectRadialBlurRenderer->SetEffectQuality(effectsDef);
        if (!failed)
            return qualityLowered ? SMART_RESTORE_COMPONENT_VIDEO_MEMORY_REDUCED_DETAIL : SMART_RESTORE_COMPONENT_VIDEO_MEMORY_SUCCESS;
        qualityLowered = true;
        if (shadowQuality > ENGINE_VIDEO_OPTION_QUALITY_NORMAL)
            shadowQuality = GetNextLowerQualitySetting(shadowQuality);
        else if (effectsQuality > ENGINE_VIDEO_OPTION_QUALITY_LOW)
            effectsQuality = GetNextLowerQualitySetting(effectsQuality);
        else if (shadowQuality > ENGINE_VIDEO_OPTION_QUALITY_LOW)
            shadowQuality = GetNextLowerQualitySetting(shadowQuality);
        else
            return SMART_RESTORE_COMPONENT_VIDEO_MEMORY_FAILED;
    }
}
