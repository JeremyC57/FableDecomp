// Leaf: ?GetPFaction@CFactionManager@@QBEPAVCFaction@@K@Z
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CVECTORMAP_ORIGINAL_FIND
#define FABLE_RETAIL_CVECTORMAP_INLINE_LOWERBOUND
#define FABLE_RETAIL_CFACTIONMANAGER_BYCRC
#include "fable_string.h"
#include "engine/CCRC.h"
#include "engine/CFactionManager.h"
CFaction* CFactionManager::GetPFaction(unsigned long crc) const
{
    TFactionMap::const_iterator it = Factions.Find(crc);
    if (it != Factions.end())
        return it->second.Get();
    return 0;
}
