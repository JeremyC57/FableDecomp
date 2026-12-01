// NEnvironmentInternal::CEnvironmentThemeResourcePallette::Build -- Load day definitions by class index.
// Inline-budget: the original visible STLport growth path proves the resize value unchanged.
// Leaf: ?Build@CEnvironmentThemeResourcePallette@NEnvironmentInternal@@QAEXABVCGameDefinitionManager@@ABVCEnvironmentDef@@ABUCEnvironmentLookupTexture@2@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_PALETTE_BUILD_PASS30
#define FABLE_RETAIL_PALETTE_MUTABLE_VECTOR_COPY_PASS30
#define FABLE_RETAIL_PALETTE_VECTOR_BASE_SIZE_PASS30
#define FABLE_RETAIL_QUICK_MENU_PAIR_ALLOCATE_PASS27
#define FABLE_RETAIL_STLP_FILL_NOINLINE
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#define FABLE_RETAIL_STLP_UNINITIALIZED_FILL_N_NOINLINE
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#define FABLE_RETAIL_PALETTE_THEME_DTOR_IMPLICIT_PASS30
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_NOINSTANTIATED
#define FABLE_RETAIL_CDEFINITIONMANAGER_PASS22_GETDEF_INDEX_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CENVIRONMENTTHEMEDAYSETDEF
#define FABLE_RETAIL_CBLENDEDENVIRONMENTTHEME_ASSIGN
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR

#include "fable_string.h"
#include "engine/CEnvironmentThemeDaySetDef.h"
#include "engine/CEnvironmentThemeResourcePallette.h"
#include "engine/CGameDefinitionManager.h"

void NEnvironmentInternal::CEnvironmentThemeResourcePallette::Build(
    const CGameDefinitionManager& def_manager, const CEnvironmentDef& environment_def,
    const CEnvironmentLookupTexture& lookup_texture)
{
    long no_theme_day_defs = def_manager.GetNoInstantiatedDefsOfType("ENVIRONMENT_THEME_DAY");
    DaySets.clear();
    DaySets.resize(no_theme_day_defs - 1);
    for (long n = 1; n < no_theme_day_defs; ++n) {
        CDefPointer<const CEnvironmentThemeDaySetDef> theme_set_def;
        def_manager.GetDef<CEnvironmentThemeDaySetDef>("ENVIRONMENT_THEME_DAY", n, &theme_set_def);
        DaySets[n - 1].Build(def_manager, environment_def, lookup_texture, *theme_set_def);
    }
}
