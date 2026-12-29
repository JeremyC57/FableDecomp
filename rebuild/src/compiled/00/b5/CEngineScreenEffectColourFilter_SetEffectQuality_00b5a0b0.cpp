// CEngineScreenEffectColourFilter::SetEffectQuality(const CEngineVideoOptionsDef&) -- render the colour filter only when the definition enables it and the display supports it
// Leaf: ?SetEffectQuality@CEngineScreenEffectColourFilter@@QAEXABVCEngineVideoOptionsDef@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B5A0B0 (`ret 4`). Reads EnableColourFilter +0x72 of the definition and EffectSupported +0x44;
// stores RenderEnabled +0x08 of the base CEngineComponent.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEVIDEOOPTIONSDEF_PASS22_FIELDS
#include "engine/CEngineVideoOptionsDef.h"
#define FABLE_RETAIL_CENGINECOMPONENT_PROTECTED
#define FABLE_RETAIL_CENGINESCREENEFFECTCOLOURFILTER
#define FABLE_RETAIL_CENGINESCREENEFFECTCOLOURFILTER_MEMBERS
#include "engine/CEngineScreenEffectColourFilter.h"

void CEngineScreenEffectColourFilter::SetEffectQuality(const CEngineVideoOptionsDef& def)
{
    if (def.EnableColourFilter && EffectSupported)
        RenderEnabled = true;
    else
        RenderEnabled = false;
}
