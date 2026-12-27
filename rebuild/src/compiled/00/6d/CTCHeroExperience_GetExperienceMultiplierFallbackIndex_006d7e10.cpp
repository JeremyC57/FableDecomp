// CTCHeroExperience::GetExperienceMultiplierFallbackIndex() const -- the place of the present fallback multiplier in the definition's list
// Leaf: ?GetExperienceMultiplierFallbackIndex@CTCHeroExperience@@QBEJXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x006D7E10, 86 bytes, thiscall, plain `ret`.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Calls: GetExperienceFallbackMultiplierForMultiplier 0x006D73D0, std::__find 0x006BCC10, __ftol2.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCHEROEXPERIENCE
#define FABLE_RETAIL_EHEROTRAINABLESTATTYPE
#define FABLE_RETAIL_CTCHEROEXPERIENCE_OUT_OF_LINE_MEMBERS
#define FABLE_RETAIL_CTCHEROEXPERIENCE_PICKUP_MULTIPLIER
#define FABLE_RETAIL_CTCHEROEXPERIENCE_FALLBACKMULTIPLIER
#define FABLE_RETAIL_CTCHEROEXPERIENCE_FALLBACKMULTIPLIER_INLINE
#define FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH
#define FABLE_RETAIL_STLP_FIND_NOINLINE_BODY
#define FABLE_RETAIL_CHEROEXPERIENCEDEF_LEVELTITLES
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CHeroExperienceDef.h"
#include "engine/CTCHeroExperience.h"
#include "stlport/fable_algorithm.h"

long CTCHeroExperience::GetExperienceMultiplierFallbackIndex() const
{
    return std::find(PDef->FallbackMultipliers.begin(), PDef->FallbackMultipliers.end(), GetExperienceFallbackMultiplier()) - PDef->FallbackMultipliers.begin();
}
