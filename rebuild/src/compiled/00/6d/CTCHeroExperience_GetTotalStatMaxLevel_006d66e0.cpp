// CTCHeroExperience::GetTotalStatMaxLevel(EHeroExperienceStatCategory category) const -- the sum of the highest levels of the stats in the category
// Leaf: ?GetTotalStatMaxLevel@CTCHeroExperience@@QBEJW4EHeroExperienceStatCategory@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006D66E0, 144 bytes, thiscall, `ret 4`.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCHEROEXPERIENCE
#define FABLE_RETAIL_EHEROTRAINABLESTATTYPE
#define FABLE_RETAIL_CTCHEROEXPERIENCE_STATVECTORS
#define FABLE_RETAIL_CTCHEROEXPERIENCE_TOTALSTAT
#define FABLE_RETAIL_CHEROSTATSDEF_STATLEVELS
#include "engine/ETCInterfaceType.h"
#include "engine/CTCHeroExperience.h"
#include "engine/CHeroStatsDef.h"

long CTCHeroExperience::GetTotalStatMaxLevel(EHeroExperienceStatCategory category) const
{
    long total = 0;
    const CHeroStatsDef* statsDef = PHeroStatsDef.operator->();
    for (unsigned int i = 0; i < statsDef->StatLevels.size(); ++i) {
        const CAbilityTrackDef& track = statsDef->StatLevels[i];
        if (track.ExperienceStat == category) {
            long maxLevel = (long)track.Abilities.size() - 1;
            if (maxLevel < 0)
                maxLevel = 0;
            total += maxLevel;
        }
    }
    return total;
}
