// NEnvironmentInternal::CEnvironmentThemePriorityStackEntry::ProcessTransitions() -- move the running theme transition on by the time gone
// Leaf: ?ProcessTransitions@CEnvironmentThemePriorityStackEntry@NEnvironmentInternal@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00887A30, 203 bytes.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: GFGetTime 0x009E1BC0, SetTheme 0x00887330, RestoreDefaultTheme 0x00887380, SetThemeWeight 0x00886D70, RebalanceWeights 0x00886200; SetDefaultThemeWeight 0x00886430 is expanded.
// The rows 0x00886430 and 0x00887B00 are this source: with the three functions in one file VC7.1 expands the calls as Fable.exe has them.
#include "engine/CEnvironmentThemePriorityStack.h"
double __fastcall GFGetTime();   // 0x009E1BC0

void NEnvironmentInternal::CEnvironmentThemePriorityStackEntry::SetDefaultThemeWeight(float weight, bool rebalance)   // 0x00886430
{
    if (weight < 0.0f)
        weight = 0.0f;
    else if (weight > 1.0f)
        weight = 1.0f;
    BaseWeight = weight;
    BaseWeightLocked = true;
    if (rebalance)
        RebalanceWeights();
}

void NEnvironmentInternal::CEnvironmentThemePriorityStackEntry::ProcessTransitions()
{
    if (ThemeTransitionActive) {
        double now = GFGetTime();
        if (now > ThemeTransitionStartTime + ThemeTransitionDuration) {
            if (ThemeTransitionTargetID >= 0)
                SetTheme(ThemeTransitionTargetID);
            else
                RestoreDefaultTheme();
            ThemeTransitionActive = false;
        } else {
            float weight = ThemeTransitionInitialWeight + (1.0f - ThemeTransitionInitialWeight) * ((now - ThemeTransitionStartTime) / ThemeTransitionDuration);
            if (ThemeTransitionTargetID >= 0)
                SetThemeWeight(ThemeTransitionTargetID, weight, true);
            else
                SetDefaultThemeWeight(weight, true);
        }
    }
}

void NEnvironmentInternal::CEnvironmentThemePriorityStack::ProcessTransitions()   // 0x00887B00
{
    for (unsigned long i = 0; i < Ents.size(); ++i)
        Ents[i].ProcessTransitions();
    Ents[0].SetDefaultThemeWeight(0.0f, true);
}
