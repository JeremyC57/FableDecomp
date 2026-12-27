// CEnvironment::CEnvironment(const CGameDefinitionManager&) -- the weather and lighting of the world: values from the environment definition, the two spell-effect objects, the themes and six priority stacks
// Leaf: ??0CEnvironment@@QAE@ABVCGameDefinitionManager@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006B4900, 824 bytes, `ret 4`. Class table: 0x0125D53C (RTTI .?AVCEnvironment@@).
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER_ENVIRONMENTDEF
#define FABLE_RETAIL_CENVIRONMENTDEF_PARENT
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_SCOPED_PTR_RESET
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_FULL
#define FABLE_RETAIL_PALETTE_THEME_DTOR_IMPLICIT_PASS30
#define FABLE_RETAIL_CIDRAWENVIRONMENT_BASE
#define FABLE_RETAIL_CIDRAWENVIRONMENTPARAMS_SCREENEFFECTS
#define FABLE_RETAIL_CIDRAWENVIRONMENTPARAMS_THEMECHANNEL_IMPLICIT
#define FABLE_RETAIL_CENVIRONMENTTHEMEPRIORITYSTACK_CTOR
#define FABLE_RETAIL_CENVIRONMENTSPELLEFFECTINTERFACE_CTOR
#define FABLE_RETAIL_CENVIRONMENTSPELLEFFECTINTERPOLATOR_CTOR
#define FABLE_RETAIL_CENVIRONMENT_THEMESTACKS
#define FABLE_RETAIL_CENVIRONMENT_TICKSTATES
#define FABLE_RETAIL_CENVIRONMENT_UPDATE
#define FABLE_RETAIL_CENVIRONMENT_VIRTUALS
#define FABLE_RETAIL_CENVIRONMENT_CTOR
#define FABLE_RETAIL_CENVIRONMENT_LIFETIME
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CEnvironment.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CEnvironmentDef.h"

CEnvironment::CEnvironment(const CGameDefinitionManager& definitions)
    : DefinitionManager(definitions)
{
    LightningStartTime = -1.0;
    GameTickState.WindDirection = C3DVector(1.0f, 0.0f, 0.0f);
    GameTickState.ThemeWindDirection = C3DVector(1.0f, 0.0f, 0.0f);
    GameTickState.WindSpeed = 0.2f;
    GameTickState.ThemeWindSpeed = 0.2f;
    GameTickState.Time = 0.0f;
    GameTickState.OverrideWindDirection = false;
    GameTickState.OldWindSpeed = 0.0f;
    RegionTheme = 0;
    LightningRandomSeed = 123;
    LightningCurrentFlashChance = 0.0f;
    GameTickState.OldWindDirection = C3DVector(1.0f, 0.0f, 0.0f);
    const CEnvironmentDef& def = DefinitionManager.PeekEnvironmentDef();
    DiffuseClampAngle = def.DiffuseClampAngle;
    SunlightAttenuatorAngleFadeStart = def.SunlightAttenuatorAngleFadeStart;
    SunlightAttenuatorAngleFadeEnd = def.SunlightAttenuatorAngleFadeEnd;
    LightningFadeInDuration = def.LightningFadeInDuration;
    LightningFadeOutDuration = def.LightningFadeOutDuration;
    LightningFlashDuration = def.LightningFlashDuration;
    LightningRainThreshold = def.LightningRainThreshold;
    LightningTheme = def.LightningTheme;
    ForcedColours = false;
    ForcedNonColourValues = false;
    ForcedEnvironmentTheme = false;
    PassedFirstUpdate = false;
    RainEnabled = true;
    SpellEffectInterface.reset(new CEnvironmentSpellEffectInterface(this));
    SpellEffectInterpolator.reset(new CEnvironmentSpellEffectInterpolator(SpellEffectInterface.get(), this));
    BuildThemes();
    for (long i = 0; i < 6; ++i) {
        PriorityStackChannels.push_back(NEnvironmentInternal::CEnvironmentThemePriorityStack(5));
        PriorityStackChannels[i].GetEntry(0).SetTheme(0);
        ThemeSet.GetBlendedTheme(GameTickState.BlendedTheme[i], 0, 12.0f);
        ThemeSet.GetBlendedTheme(PrevGameTickState.BlendedTheme[i], 0, 12.0f);
    }
}
