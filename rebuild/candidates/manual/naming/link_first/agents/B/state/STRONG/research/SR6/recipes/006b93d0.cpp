// Leaf: ?GetPFaction@CFactionManager@@QBEPAVCFaction@@ABVCCharString@@@Z
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETCRC_INLINE
#define FABLE_RETAIL_CVECTORMAP_ORIGINAL_FIND
#define FABLE_RETAIL_CVECTORMAP_INLINE_LOWERBOUND
#define FABLE_RETAIL_CFACTIONMANAGER_BYCRC
#include "fable_string.h"
#include "engine/CCRC.h"
#include "engine/CFactionManager.h"
inline CFaction* CFactionManager::GetPFaction(unsigned long crc) const
{
    TFactionMap::const_iterator it = Factions.Find(crc);
    if (it != Factions.end())
        return it->second.Get();
    return 0;
}
CFaction* CFactionManager::GetPFaction(const CCharString& name) const
{
    return GetPFaction(name.GetCRC());
}
