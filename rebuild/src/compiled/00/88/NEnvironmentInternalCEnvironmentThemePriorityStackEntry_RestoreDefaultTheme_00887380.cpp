// NEnvironmentInternal::CEnvironmentThemePriorityStackEntry::RestoreDefaultTheme() -- drop every theme weight, stop any transition, give the base theme full weight
// Leaf: ?RestoreDefaultTheme@CEnvironmentThemePriorityStackEntry@NEnvironmentInternal@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00887380, 49 bytes.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb. Callee: vector<CThemeWeight>::resize 0x00889440.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY   // only declared: resize is 0x00889440
#include "engine/CEnvironmentThemePriorityStackEntry.h"

void NEnvironmentInternal::CEnvironmentThemePriorityStackEntry::RestoreDefaultTheme()
{
    ThemeTransitionActive = false;
    Themes.resize(0);
    BaseWeight = 1.0f;
}
