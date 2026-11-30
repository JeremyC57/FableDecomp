// NEnvironmentInternal::CEnvironmentThemePriorityStackEntry::StartThemeTransition(long themeID, float duration) -- record the target theme,
// mark the transition active, stamp the start time, keep the duration and the theme's current weight as the transition's initial weight
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008861D0, length 46 bytes.
// Callees: GFGetTime @ 0x009E1BC0 (a double in st0, stored straight into ThemeTransitionStartTime),
// NEnvironmentInternal::CEnvironmentThemePriorityStackEntry::GetThemeWeight(long) @ 0x00886160 (on `this`; a float in st0 stored into
// ThemeTransitionInitialWeight). Shape: the theme stays in edi for the weight call, the duration is stored between the push and the call;
// `ret 8`.
// Layout (engine/CEnvironmentThemePriorityStackEntry.h, Ego_r.pdb, 48 bytes asserted): ThemeTransitionTargetID +0x14,
// ThemeTransitionInitialWeight +0x18, ThemeTransitionActive +0x1c, ThemeTransitionStartTime +0x20, ThemeTransitionDuration +0x28.
// Names (NF554, 2026-11-30): ported onto the engine header (PDB spelling bound by the landed caller 0x006B37A0); was a row-local
// CEnvironmentThemePriorityStackEntry with a `long` duration.
// Leaf: ?StartThemeTransition@CEnvironmentThemePriorityStackEntry@NEnvironmentInternal@@QAEXJM@Z
#include "rebuild_abi.h"
#include "engine/GFGetTime.h"
#include "engine/CEnvironmentThemePriorityStackEntry.h"

void NEnvironmentInternal::CEnvironmentThemePriorityStackEntry::StartThemeTransition(long themeID, float duration)
{
    ThemeTransitionTargetID = themeID;
    ThemeTransitionActive = true;
    ThemeTransitionStartTime = GFGetTime();
    ThemeTransitionDuration = duration;
    ThemeTransitionInitialWeight = GetThemeWeight(themeID);
}
