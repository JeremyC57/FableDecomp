// GetAccuracyPercentageFromThingAtBuildUpTime(const CThing& thing, CDefPointer<const CHeroCombatDef> def, float buildUpTime) -- the accuracy of a shot from the stat and the time of aiming
// Leaf: ?GetAccuracyPercentageFromThingAtBuildUpTime@?A0xaa275514@@YIMABVCThing@@V?$CDefPointer@$$CBVCHeroCombatDef@@@@M@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00789D90, 202 bytes, __fastcall, `ret 8`.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb (in an anonymous namespace).
// A function of the unit alone. Calls: GetTrainableStatLevel 0x006D6520, GetTrainableStatMaxLevel 0x006D6770, CVectorMap::lower_bound 0x004365B0.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTCHEROEXPERIENCE
#define FABLE_RETAIL_EHEROTRAINABLESTATTYPE
#define FABLE_RETAIL_FIRE_RANGED_WEAPON
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CTCHeroExperience.h"
#include "engine/CHeroCombatDef.h"

namespace {
float FABLE_FASTCALL GetAccuracyPercentageFromThingAtBuildUpTime(const CThing& thing, CDefPointer<const CHeroCombatDef> def, float buildUpTime)
{
    float statFraction = 1.0f;
    const CTCHeroExperience* experience;
    if (thing.PeekTC(TCI_HERO_EXPERIENCE, &experience))
        statFraction = (float)experience->GetTrainableStatLevel(HERO_STAT_SKILL_ACCURACY) / (float)experience->GetTrainableStatMaxLevel(HERO_STAT_SKILL_ACCURACY);
    float accuracy = (def->RangedAccuracyPercentWithStats.LowValue
                      + (def->RangedAccuracyPercentWithStats.HighValue - def->RangedAccuracyPercentWithStats.LowValue) * statFraction)
                     * (def->RangedAccuracyPercentFractionWithBuildup.LowValue
                        + (def->RangedAccuracyPercentFractionWithBuildup.HighValue - def->RangedAccuracyPercentFractionWithBuildup.LowValue) * buildUpTime);
    return std::min(accuracy, 100.0f);
}
}

// Fidelity: scaffolding, not retail: keeps the function of the unit in the object.
float (FABLE_FASTCALL* ReferenceGetAccuracyPercentageFromThingAtBuildUpTime)(const CThing&, CDefPointer<const CHeroCombatDef>, float) = GetAccuracyPercentageFromThingAtBuildUpTime;
