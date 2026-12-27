// CTCHeroExperience::GetRunningNumHits() const -- the hits counted toward the next multiplier
// Leaf: ?GetRunningNumHits@CTCHeroExperience@@QBEJXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x006D63A0, 77 bytes, thiscall, plain `ret`.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Calls: __ftol2.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCHEROEXPERIENCE
#define FABLE_RETAIL_EHEROTRAINABLESTATTYPE
#define FABLE_RETAIL_CTCHEROEXPERIENCE_STATVECTORS
#define FABLE_RETAIL_CTCHEROEXPERIENCE_OUT_OF_LINE_MEMBERS
#include "engine/ETCInterfaceType.h"
#include "engine/CTCHeroExperience.h"
#include "engine/CHeroExperienceDef.h"

long CTCHeroExperience::GetRunningNumHits() const
{
    float perUnit = PDef->ExperienceMultiplierParamPerUnitComboMultiplier;
    float multiplier = ExperienceMultiplierParam / perUnit + 1.0f;
    float fraction = multiplier - (long)multiplier;
    if (fraction < 0.0f)
        fraction = 0.0f;
    return (long)(fraction / perUnit * 4.0f);
}
