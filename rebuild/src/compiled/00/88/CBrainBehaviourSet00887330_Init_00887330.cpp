// NEnvironmentInternal::CEnvironmentThemePriorityStackEntry::SetTheme(long) -- one theme at full weight, nothing of the base theme, no transition
// Leaf: ?SetTheme@CEnvironmentThemePriorityStackEntry@NEnvironmentInternal@@QAEXJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00887330, 73 bytes, `ret 4`.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb; none of them has a SetOnlyTheme, the name this row had. Callee: vector<CThemeWeight>::resize 0x00889440.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY   // only declared: resize is 0x00889440
#include "engine/CEnvironmentThemePriorityStackEntry.h"

void NEnvironmentInternal::CEnvironmentThemePriorityStackEntry::SetTheme(long theme)
{
    Themes.resize(1);
    Themes[0].ThemeID = theme;
    Themes[0].Weight = 1.0f;
    BaseWeight = 0.0f;
    ThemeTransitionActive = false;
}
