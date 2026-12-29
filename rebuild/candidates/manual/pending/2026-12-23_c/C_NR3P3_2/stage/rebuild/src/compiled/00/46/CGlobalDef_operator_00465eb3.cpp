// CGlobalDef::operator=(const CGlobalDef&) -- memberwise copy of the def: CParentDefClassBase part, then every CGlobalDef member in declaration order; returns *this
// Leaf: ??4CGlobalDef@@QAEAAV0@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00465EB3.
// Pragma: #pragma optimize("s", on) -- the def module is size-optimised (every copy goes through eax/al).
// Callees: CParentDefClassBase::operator= @ 0x00431ED0, CCharString::operator= @ 0x0099EFB0, the _Rb_tree::operator= of std::map<long, CCharString> @ 0x00466152, std::vector<CCharString>::operator= @ 0x00432EE9, std::vector<NSpeechGainManager::CDialogueLayerDef>::operator= @ 0x00466281.
// Identity: the catalog label "CParentDefClassBase::operator=" is propagated. Slot 19 (Copy) of CGlobalDef's
// vtable 0x01234C8C is the 5-byte `jmp` at 0x00465EAE right before this body (rtti-vtables.tsv).
// Layout: PDB CGlobalDef members from +0x40 sit at retail +0x3c (retail CParentDefClassBase 0x3c bytes; retail
// STLport vectors/maps are 12 bytes where the PDB has 16). Names and order are the PDB's.
// Shape: compiler-generated memberwise assignment written out; scalars and small structs are copied inline,
// strings/containers through their out-of-line operator=.
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#include "engine/CGlobalDef.h"

CGlobalDef& CGlobalDef::operator=(const CGlobalDef& other)
{
    CParentDefClassBase::operator=(other);
    ControlSchemePC = other.ControlSchemePC;
    ControlSchemePCAggressive = other.ControlSchemePCAggressive;
    ControlSchemeXBOX = other.ControlSchemeXBOX;
    ControlSchemeXBOXAggressive = other.ControlSchemeXBOXAggressive;
    PhysicsTexture = other.PhysicsTexture;
    InvalidThemeStandin = other.InvalidThemeStandin;
    DefaultEngineThemeDef = other.DefaultEngineThemeDef;
    StaticMapGenerationEstimatedMaxCameraHeightAboveLandscape = other.StaticMapGenerationEstimatedMaxCameraHeightAboveLandscape;
    GraphicWeaponTrail = other.GraphicWeaponTrail;
    GraphicWeaponTrail2 = other.GraphicWeaponTrail2;
    GraphicWeaponTrailArrow = other.GraphicWeaponTrailArrow;
    WeaponTrailAlpha = other.WeaponTrailAlpha;
    WeaponTrailAlphaFadeOffTime = other.WeaponTrailAlphaFadeOffTime;
    WeaponTrailArrowAlpha = other.WeaponTrailArrowAlpha;
    WeaponTrailArrowAlphaFadeOffTime = other.WeaponTrailArrowAlphaFadeOffTime;
    WeaponTrialNumFramesToFadeOut = other.WeaponTrialNumFramesToFadeOut;
    HealthPickupValue = other.HealthPickupValue;
    RespawnDelay = other.RespawnDelay;
    ScrabbleAngle = other.ScrabbleAngle;
    SlideAngle = other.SlideAngle;
    MaxFollowers = other.MaxFollowers;
    PickupGoldSoundCriteria = other.PickupGoldSoundCriteria;
    PickupItemSoundCriteria = other.PickupItemSoundCriteria;
    OnClickSoundCriteria = other.OnClickSoundCriteria;
    EditorSpangleCursor = other.EditorSpangleCursor;
    EditorCircleSprite = other.EditorCircleSprite;
    EditorSecondaryCircleSprite = other.EditorSecondaryCircleSprite;
    TestSpeech = other.TestSpeech;
    MimeSpeechIndex = other.MimeSpeechIndex;
    AdultSleepTimeStart = other.AdultSleepTimeStart;
    AdultSleepTimeEnd = other.AdultSleepTimeEnd;
    ChildSleepTimeStart = other.ChildSleepTimeStart;
    ChildSleepTimeEnd = other.ChildSleepTimeEnd;
    ElderlySleepTimeStart = other.ElderlySleepTimeStart;
    ElderlySleepTimeEnd = other.ElderlySleepTimeEnd;
    CreatureGeneratorRegenDelaySeconds = other.CreatureGeneratorRegenDelaySeconds;
    Music = other.Music;
    AgeIncreasePerLevelUp = other.AgeIncreasePerLevelUp;
    E3BodgeFireflyGraphic = other.E3BodgeFireflyGraphic;
    SwitchGraphic = other.SwitchGraphic;
    TrackGraphic = other.TrackGraphic;
    ConversationCameras = other.ConversationCameras;
    PermittedAINarrators = other.PermittedAINarrators;
    DialogueLayers = other.DialogueLayers;
    OpinionDebugIndicatorIcon = other.OpinionDebugIndicatorIcon;
    WifeLoveIndicatorIcon = other.WifeLoveIndicatorIcon;
    WifeEngagedIndicatorIcon = other.WifeEngagedIndicatorIcon;
    WifeMarriedIndicatorIcon = other.WifeMarriedIndicatorIcon;
    ExpressionIndicatorIcon = other.ExpressionIndicatorIcon;
    FollowerIndicatorIcon = other.FollowerIndicatorIcon;
    EmoteIconDrawDistance = other.EmoteIconDrawDistance;
    AngleToBeConsideredVertical = other.AngleToBeConsideredVertical;
    SoundGainLowerValueWhenInsideOutside = other.SoundGainLowerValueWhenInsideOutside;
    TeleportOutParticleEffect = other.TeleportOutParticleEffect;
    TeleportFadeOutTimeInSeconds = other.TeleportFadeOutTimeInSeconds;
    TeleportInParticleEffect = other.TeleportInParticleEffect;
    TeleportFadeInTimeInSeconds = other.TeleportFadeInTimeInSeconds;
    DamageForMaximumBlood = other.DamageForMaximumBlood;
    return *this;
}