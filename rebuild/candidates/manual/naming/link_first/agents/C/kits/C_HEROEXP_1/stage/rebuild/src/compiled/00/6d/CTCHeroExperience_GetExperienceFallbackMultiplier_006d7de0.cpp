// CTCHeroExperience::GetExperienceFallbackMultiplier() const -- the fallback multiplier for the present pick-up multiplier
// Leaf: ?GetExperienceFallbackMultiplier@CTCHeroExperience@@QBEJXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x006D7DE0, 43 bytes, thiscall, plain `ret`.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Calls: GetExperienceFallbackMultiplierForMultiplier 0x006D73D0, __ftol2.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCHEROEXPERIENCE
#define FABLE_RETAIL_EHEROTRAINABLESTATTYPE
#define FABLE_RETAIL_CTCHEROEXPERIENCE_OUT_OF_LINE_MEMBERS
#define FABLE_RETAIL_CTCHEROEXPERIENCE_PICKUP_MULTIPLIER
#define FABLE_RETAIL_CTCHEROEXPERIENCE_FALLBACKMULTIPLIER
#define FABLE_RETAIL_CHEROEXPERIENCEDEF_LEVELTITLES
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CHeroExperienceDef.h"
#include "engine/CTCHeroExperience.h"

long CTCHeroExperience::GetExperienceFallbackMultiplier() const
{
    return GetExperienceFallbackMultiplierForMultiplier(GetExperiencePickUpMultiplier());
}
