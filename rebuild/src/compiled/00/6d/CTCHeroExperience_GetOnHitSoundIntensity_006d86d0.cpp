// CTCHeroExperience::GetOnHitSoundIntensity() const -- the highest sound threshold, scaled by how far the multiplier has come from its fallback to the next one
// Leaf: ?GetOnHitSoundIntensity@CTCHeroExperience@@ABEJXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x006D86D0, 153 bytes, thiscall, plain `ret`.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Calls: GetNextExperienceFallbackMultiplier 0x006D7430, GetExperienceFallbackMultiplierForMultiplier 0x006D73D0, the map iterator's operator-- 0x006DA140, __ftol2.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_STLP_TREE_DEC_OUTOFLINE
#define FABLE_RETAIL_STLP_LIST_REVERSE
#define FABLE_RETAIL_STLP_MAP_REVERSE
#define FABLE_RETAIL_CATTACKHISTORYCOMBO
#define FABLE_RETAIL_CTCHEROEXPERIENCE
#define FABLE_RETAIL_CTCHEROEXPERIENCE_OUT_OF_LINE_MEMBERS
#define FABLE_RETAIL_CTCHEROEXPERIENCE_PICKUP_MULTIPLIER
#define FABLE_RETAIL_CTCHEROEXPERIENCE_FALLBACKMULTIPLIER
#define FABLE_RETAIL_CTCHEROEXPERIENCE_FALLBACKMULTIPLIER_INLINE
#define FABLE_RETAIL_CHEROEXPERIENCEDEF_TRANSFER
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CHeroExperienceDef.h"
#include "engine/CTCHeroExperience.h"

long CTCHeroExperience::GetOnHitSoundIntensity() const
{
    long top_multiplier = GetNextExperienceFallbackMultiplier() - 1;
    long bottom_multiplier = GetExperienceFallbackMultiplier();
    long max_intensity = PDef->SoundIntensityThresholds.rbegin()->first;
    long multiplier = GetExperiencePickUpMultiplier();
    return (long)(max_intensity - max_intensity * (float)(top_multiplier - multiplier) / (top_multiplier - bottom_multiplier));
}
