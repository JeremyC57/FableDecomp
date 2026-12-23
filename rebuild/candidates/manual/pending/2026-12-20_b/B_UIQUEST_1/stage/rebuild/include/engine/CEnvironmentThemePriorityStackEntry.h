#ifndef FABLE_CENVIRONMENTTHEMEPRIORITYSTACKENTRY_H
#define FABLE_CENVIRONMENTTHEMEPRIORITYSTACKENTRY_H
#include "engine/CEnvironmentThemeResourcePallette.h"
namespace NEnvironmentInternal {
class CEnvironmentThemePriorityStackEntry {
#ifdef FABLE_RETAIL_CENVIRONMENTTHEMEPRIORITYSTACKENTRY_THEMEWEIGHT_ACCESS
public:
    // Opt-in (rows 0x00885CA0 0x00885D90 0x00885DD0 0x00885E60 0x00888EE0 0x008890F0, the vector helpers of the theme weights): their
    // explicit instantiations name the private struct. Access device only, no layout change.
#endif
    struct CThemeWeight {
        long ThemeID;
        float Weight;
        bool LockWeight;
    };
#ifdef FABLE_RETAIL_CENVIRONMENTTHEMEPRIORITYSTACKENTRY_THEMEWEIGHT_ACCESS
private:
#endif
#ifdef FABLE_RETAIL_CENVIRONMENTTHEMEPRIORITYSTACKENTRY_STACK_FRIEND
    // Opt-in (agentNF25b, row 0x008889C0 CEnvironmentThemePriorityStack::CalculateTheme): the owning stack reads BaseWeight (+0x00)
    // of each entry directly (0x00888A0B `fsub dword [ecx]`); access device only, no layout change.
    friend class CEnvironmentThemePriorityStack;
#endif
    float BaseWeight;
    bool BaseWeightLocked;
    CArray<CThemeWeight> Themes;
    long ThemeTransitionTargetID;
    float ThemeTransitionInitialWeight;
    bool ThemeTransitionActive;
    double ThemeTransitionStartTime;
    float ThemeTransitionDuration;
public:
    void SetTheme(long);
    void RestoreDefaultTheme();
    void SetThemeWeight(long,float,bool);
    void SetDefaultThemeWeight(float,bool);
    void StartThemeTransition(long,float);
    void TransitionToDefaultTheme(float);
    float GetLevelThemeWeight() const;
    void BlendInLevel(CBlendedEnvironmentTheme&,const CBlendedEnvironmentTheme&,float,const CEnvironmentThemeResourcePallette&) const;
    void ProcessTransitions();
    void RebalanceWeights();
    float GetThemeWeight(long);
    void GetLevelTheme(CBlendedEnvironmentTheme&,float,const CEnvironmentThemeResourcePallette&);
};
}
FABLE_STATIC_ASSERT_AT(39, sizeof(NEnvironmentInternal::CEnvironmentThemePriorityStackEntry)==48);
#endif
