// CEngineWeatherRenderer::SetEffectQuality(const CEngineVideoOptionsDef&) -- render the weather only when the definition enables it, and take the largest particle percentage from its weather density
// Leaf: ?SetEffectQuality@CEngineWeatherRenderer@@QAEXABVCEngineVideoOptionsDef@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B50C60 (`ret 4`). Reads EnableWeatherEffects +0x71 and WeatherDensity +0x74 of the definition.
// `_pad_0x08[0]` is the member RenderEnabled of the base CEngineComponent (+0x08): the shared header lays the base out as bytes.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEVIDEOOPTIONSDEF_PASS22_FIELDS
#include "engine/CEngineVideoOptionsDef.h"
#define FABLE_RETAIL_CENGINEWEATHERRENDERER_SETEFFECTQUALITY
#include "engine/CEngineWeatherRenderer.h"

void CEngineWeatherRenderer::SetEffectQuality(const CEngineVideoOptionsDef& def)
{
    _pad_0x08[0] = def.EnableWeatherEffects;
    MaximumWeatherParticlePercentage = def.WeatherDensity;
}
