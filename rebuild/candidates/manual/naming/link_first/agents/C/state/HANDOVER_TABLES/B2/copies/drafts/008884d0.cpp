// NEnvironmentInternal::CEnvironmentThemePriorityStackEntry::GetLevelTheme
// Inline-budget: plain source and /d2inlS10 expand resize; use existing scoped header control to retain native resize and nontrivial range-destroy COMDAT calls.
// Leaf: ?GetLevelTheme@CEnvironmentThemePriorityStackEntry@NEnvironmentInternal@@QAEXAAVCBlendedEnvironmentTheme@2@MABVCEnvironmentThemeResourcePallette@2@@Z
// Retail: 0x008884d0, 514 bytes, thiscall.
// Flags: /Gr
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_PALETTE_THEME_DTOR_IMPLICIT_PASS30
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_RESERVE
#define FABLE_RETAIL_STLP_VECTOR_RESERVE_ALLOCATE_AND_COPY
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CRGBFLOATCOLOUR_WEIGHTED
#define FABLE_RETAIL_BLENDED_WEIGHTED
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CBLENDEDENVIRONMENTTHEME_ASSIGN
#define FABLE_RETAIL_CBLENDEDENVIRONMENTTHEME_COPY_CTOR_DECL   // 0x008894A0: called
#define FABLE_RETAIL_STLP_VECTOR_ERASE_CONST_SOURCE   // resize 0x0088A520 calls __copy<const T*, T*> 0x00889830
#include "rebuild_abi.h"
#include "engine/CEnvironmentThemePriorityStackEntry.h"
void NEnvironmentInternal::CEnvironmentThemePriorityStackEntry::GetLevelTheme(CBlendedEnvironmentTheme& result,float time_of_day,const CEnvironmentThemeResourcePallette& theme_palette) {
    if(Themes.size()==1) {
        theme_palette.GetBlendedTheme(result,Themes[0].ThemeID,time_of_day);
        return;
    }
    CArray<CBlendedEnvironmentTheme> themes;
    CArray<float> weights;
    themes.reserve(Themes.size());
    weights.reserve(Themes.size());
    for(long n=0;n<Themes.size();++n) {
        const unsigned int index=themes.size();
        themes.resize(index+1,CBlendedEnvironmentTheme());
        theme_palette.GetBlendedTheme(themes[index],Themes[n].ThemeID,time_of_day);
        weights.push_back(Themes[n].Weight);
    }
    result.SetAsWeightedBlendOfThemes(themes,weights);
}