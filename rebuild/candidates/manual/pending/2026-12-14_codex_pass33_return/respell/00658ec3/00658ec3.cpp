// Leaf: ?BuildingContainsCorrectVillagers@CTCVillage@@AAE_NPAVCThingBuilding@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_GUARD_FRAMEUPDATE_PASS29
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGAICREATURE_HOMEBUILDING
#define FABLE_RETAIL_CTHINGAICREATURE_SAVE
#define FABLE_RETAIL_CTHINGAICREATURE_WORKBUILDING
#define FABLE_RETAIL_CTHINGAICREATURE_BUILDING_GETTERS_PASS26
#define FABLE_RETAIL_CTCVILLAGE
#define FABLE_RETAIL_UPDATE_CURFEW_PASS29
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_IS_THING_ALIVE_NOINLINE
#include "engine/CThingAICreature.h"
#include "engine/CTCVillage.h"
#include "engine/ThingAlive.h"

#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
bool CTCVillage::BuildingContainsCorrectVillagers(CThingBuilding* building)
{
    if (!IS_THING_ALIVE(building)) return false;
    typedef std::list<CIntelligentPointer<CThingAICreature> > Villagers;
    for (Villagers::iterator i=VillagePeople.begin(); i!=VillagePeople.end(); ++i) {
        CIntelligentPointer<CThingAICreature>& villager = *i;
        if (IS_THING_ALIVE(villager)) {
            CThingBuilding* home = villager->GetHomeBuilding();
            bool inside = building->IsPointInside(villager->GetPos());
            if (home == building) {
                if (!inside) return false;
            } else if (inside) return false;
        }
    }
    return true;
}
