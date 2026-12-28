// CNavigatorManager::IsNavigationMapLoaded(long) const -- a quad tree stands in the list for this map
// Leaf: ?IsNavigationMapLoaded@CNavigatorManager@@QBE_NJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A14E80. Name: FableWin.pdb and Ego_r.pdb.
// Layout: QuadTrees +0x24; Index +0x08 of an entry.
#define FABLE_RETAIL_CNAVIGATORMANAGER
#define FABLE_RETAIL_CNAVIGATORMANAGER_LEVELMAPS
#define FABLE_RETAIL_NAV_ACTIVATE_MAP_PASS30
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C2DBOXI
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CNavigatorManager.h"
bool CNavigatorManager::IsNavigationMapLoaded(long map) const
{
    for (std::list<CNavQuadTreeMap>::const_iterator it = QuadTrees.begin(); it != QuadTrees.end(); ++it) {
        if (it->Index == map)
            return true;
    }
    return false;
}
