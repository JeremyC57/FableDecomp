// Leaf: ?BuildFromSource@CBlendedEnvironmentTheme@NEnvironmentInternal@@QAEXABVCEnvironmentDef@@ABUCEnvironmentLookupTexture@2@ABVCEnvironmentThemeDaySetDef@@ABVCEnvironmentThemeDef@@J@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_PALETTE_BUILD_PASS30
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CENVIRONMENTDEF_PARENT
#define FABLE_RETAIL_CENVIRONMENTTHEMEDAYSETDEF
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#include "fable_string.h"
#include "engine/CEnvironmentDef.h"
#include "engine/CEnvironmentThemeDaySetDef.h"
#include "engine/CEnvironmentLookupTexture.h"
#include "engine/CBlendedEnvironmentTheme.h"

void NEnvironmentInternal::CBlendedEnvironmentTheme::BuildFromSource(const CEnvironmentDef& environment,
                                                                      const CEnvironmentLookupTexture& lookup,
                                                                      const CEnvironmentThemeDaySetDef& daySet,
                                                                      const CEnvironmentThemeDef& theme, long column)
{
    TimeOfDay = theme.TimeOfDay;
    Colours[0] = lookup.LookupFloatColour(column, environment.DiffuseLookupRow);
    Colours[1] = lookup.LookupFloatColour(column, environment.AmbientLookupRow);
    Colours[2] = lookup.LookupFloatColour(column, environment.BacklightLookupRow);
    Colours[3] = lookup.LookupFloatColour(column, environment.ReflectionLookupRow);
    Colours[4] = lookup.LookupFloatColour(column, environment.MistEffectColourLookupRow);
    Colours[5] = lookup.LookupFloatColour(column, environment.FogColourLookupRow);
    Colours[6] = lookup.LookupFloatColour(column, environment.SunColourLookupRow);
    Colours[7] = lookup.LookupFloatColour(column, environment.CloudColourLookupRow);
    Colours[10] = lookup.LookupFloatColour(column, environment.SunFlareColourLookupRow);
    Colours[11] = lookup.LookupFloatColour(column, environment.LensFlareColourLookupRow);
    Colours[8] = lookup.LookupFloatColour(column, environment.MoonColourLookupRow);
    Colours[9] = lookup.LookupFloatColour(column, environment.StarsColourLookupRow);
    Colours[12] = lookup.LookupFloatColour(column, environment.SkyGradientTopLookupRow);
    Colours[13] = lookup.LookupFloatColour(column, environment.SkyGradientBottomLookupRow);
    Colours[14] = lookup.LookupFloatColour(column, environment.WaterColourLookupRow);
    Colours[15] = lookup.LookupFloatColour(column, environment.SeaColourLookupRow);
    Colours[5].A = lookup.LookupFloatColour(column, environment.FogAlphaLookupRow).R;
    Colours[12].A = lookup.LookupFloatColour(column, environment.SkyGradientTopAlphaLookupRow).R;
    Colours[13].A = lookup.LookupFloatColour(column, environment.SkyGradientBottomAlphaLookupRow).R;
    Colours[16] = lookup.LookupFloatColour(column, environment.GlowThresholdColourLookupRow);
    Colours[17] = lookup.LookupFloatColour(column, environment.GlowBloomColourLookupRow);
    Colours[18] = lookup.LookupFloatColour(column, environment.SunlightAttenuatorColourLookupRow);
    Scalers[2] = theme.WaterColourToReflectionBlend;
    Scalers[3] = theme.WaterAlphaFactor;
    Scalers[4] = theme.WaterSpecularHightlightFactor;
    Scalers[0] = theme.CloudLowerLayerSpeedMultiplier;
    Scalers[1] = theme.CloudUpperLayerSpeedMultiplier;
    Scalers[5] = (float)(theme.MoonLit ? 1.0 : 0.0);
    Scalers[6] = theme.FogStartZ;
    Scalers[7] = theme.FogEndZ;
    Scalers[15] = theme.RainStrength;
    Scalers[17] = theme.LightningFrequency;
    Scalers[14] = theme.SnowStrength;
    Scalers[16] = theme.MistMaxAlpha;
    Scalers[18] = theme.GlowThresholdScale;
    Scalers[19] = theme.GlowBloomScale;
    Scalers[20] = theme.GlowMotionBlur;
    Scalers[8] = daySet.SunTilt;
    Scalers[9] = daySet.SunRotate;
    Scalers[10] = daySet.SunHeight;
    Scalers[11] = daySet.MoonTilt;
    Scalers[12] = daySet.MoonRotate;
    Scalers[13] = daySet.MoonHeight;
    Scalers[21] = theme.ShadowFactor;
    Scalers[22] = theme.FadedShadowFactor;
    Scalers[23] = theme.WaterRefractionBlendStart;
    Scalers[24] = theme.WaterRefractionBlendEnd;
    Scalers[25] = theme.WaterFlowSpeedFactor;
    Scalers[26] = theme.WaterOscilationSpeed;
    Scalers[27] = theme.WaterSwellFactor;
    Scalers[28] = theme.WaterShoreSwellFactor;
    Scalers[29] = theme.WaterReflectionOffset;
    TextureSets[0].Textures.push_back(theme.SkyTexture0);
    TextureSets[0].Textures.push_back(theme.SkyTexture1);
    TextureSets[0].Blends.push_back(1.0f - theme.SkyTexture1Blend);
    TextureSets[0].Blends.push_back(theme.SkyTexture1Blend);
    TextureSets[2].Textures.push_back(theme.CloudLowerLayerTexture0);
    TextureSets[2].Textures.push_back(theme.CloudLowerLayerTexture1);
    TextureSets[2].Blends.push_back(1.0f - theme.CloudLowerLayerTexture1Blend);
    TextureSets[2].Blends.push_back(theme.CloudLowerLayerTexture1Blend);
    TextureSets[1].Textures.push_back(theme.CloudUpperLayerTexture0);
    TextureSets[1].Textures.push_back(theme.CloudUpperLayerTexture0);
    TextureSets[1].Blends.push_back(1.0f - theme.CloudUpperLayerTexture1Blend);
    TextureSets[1].Blends.push_back(theme.CloudUpperLayerTexture1Blend);
}
