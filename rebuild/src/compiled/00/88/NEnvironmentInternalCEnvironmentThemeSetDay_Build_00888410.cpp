// Leaf: ?Build@CEnvironmentThemeSetDay@NEnvironmentInternal@@QAEXABVCGameDefinitionManager@@ABVCEnvironmentDef@@ABUCEnvironmentLookupTexture@2@ABVCEnvironmentThemeDaySetDef@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_PALETTE_BUILD_PASS30
#define FABLE_RETAIL_PALETTE_DAY_ASSIGNMENT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CENVIRONMENTTHEMEDAYSETDEF
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
#define FABLE_RETAIL_STLP_VECTOR
#include "fable_string.h"
#include "engine/CEnvironmentThemeDaySetDef.h"
#include "engine/CEnvironmentThemeResourcePallette.h"

namespace NEnvironmentInternal {
void CEnvironmentThemeSetDay::Build(const CGameDefinitionManager&, const CEnvironmentDef& environment,
                                    const CEnvironmentLookupTexture& lookup,
                                    const CEnvironmentThemeDaySetDef& day)
{
    long count = day.TimeTheme.size();
    Themes.resize(count, CBlendedEnvironmentTheme());
    for (long i = 0; i < count; ++i)
        Themes[i].BuildFromSource(environment, lookup, day, day.TimeTheme[i], day.ColourLookupColumn + i);
}
}
