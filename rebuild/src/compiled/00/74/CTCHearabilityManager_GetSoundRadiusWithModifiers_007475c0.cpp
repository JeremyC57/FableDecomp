// CTCStealth::GetAudibilityMultiplier() const -- how far the thing is heard: the multiplier for the stealth level, times the one in the stats of the hero
// Leaf: ?GetAudibilityMultiplier@CTCStealth@@QBEMXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x007475C0, 150 bytes, thiscall, plain `ret`.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb. The only caller is CTCStealth::UpdateHearability 0x007479B0, and CTCStealth::GetVisibilityMultiplier 0x00747660 follows; no PDB file has a class CTCHearabilityManager.
// Calls: CTCHeroExperience::GetSoundRadiusMultiplier 0x006D65E0, CVectorMap::lower_bound 0x004365B0.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTCHEROEXPERIENCE
#define FABLE_RETAIL_EHEROTRAINABLESTATTYPE
#define FABLE_RETAIL_CTCHEROEXPERIENCE_STATVECTORS
#define FABLE_RETAIL_CTCHEROEXPERIENCE_OUT_OF_LINE_MEMBERS
#define FABLE_RETAIL_CTCHEROSTATS
#define FABLE_RETAIL_CTCHEROSTATS_SERIALISE
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CTCHeroExperience.h"
#include "engine/CTCHeroStats.h"
#include "engine/C3DVector.h"
#include "engine/CTCStealth.h"

float CTCStealth::GetAudibilityMultiplier() const
{
    float multiplier = 1.0f;
    const CTCHeroExperience* experience;
    if (GetParentThing().PeekTC(TCI_HERO_EXPERIENCE, &experience))
        multiplier = experience->GetSoundRadiusMultiplier();
    const CTCHeroStats* stats;
    if (GetParentThing().PeekTC(TCI_HERO_STATS, &stats))
        return stats->SoundRadiusMultiplier * multiplier;
    return multiplier;
}
