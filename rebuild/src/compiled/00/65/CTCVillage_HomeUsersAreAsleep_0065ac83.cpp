// CTCVillage::HomeUsersAreAsleep(CThingBuilding* home) -- true when the building has at least one living villager calling it home and every such villager is asleep in bed
// Leaf: ?HomeUsersAreAsleep@CTCVillage@@AAE_NPAVCThingBuilding@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0065AC83, 180 bytes (`ret 4`, `leave`): size mode with a frame pointer. Ego_r.pdb
//   `?HomeUsersAreAsleep@CTCVillage@@AAE_NPAVCThingBuilding@@@Z`.
// Callees: IS_THING_ALIVE<CIntelligentPointer<CThingAICreature> > 0x004AB8F0 (__fastcall); CBaseIntelligentPointer::GetPItem() const 0x00A01B50;
//   std::bitset<274>::test 0x00410DE0 and CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound 0x0040F020 (both from the expanded GetTC, TCI_ENTITY_MODE_MANAGER);
//   CTCCreatureModeManager::GetCurrentMode() const 0x0073A6E0; the mode's GetType (vtable slot 1).
// Classes: all from the shared headers, with the switches of the landed sister row UpdateCurfew 0x0065AD37.
// Shape: the result is a named bool, set when a home user is found; the mode manager comes from the unchecked out-parameter GetTC (the absent arm reads the lookup key's
//   frame word); an awake home user returns false straight away.
#define FABLE_RETAIL_STLP_BITSET_TEST_SPEED_OWNER_PASS27
#define FABLE_RETAIL_CTHING_HASTC_FORCEINLINE
#define FABLE_RETAIL_CVECTORMAP_FORCEINLINE_FIND
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_UPDATE_CURFEW_PASS29
#define FABLE_RETAIL_CTCVILLAGE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGAICREATURE_HOMEBUILDING
#define FABLE_RETAIL_CTHINGAICREATURE_WORKBUILDING
#define FABLE_RETAIL_CTHINGAICREATURE_BUILDING_GETTERS_PASS26
#define FABLE_RETAIL_CTHINGAICREATURE_SAVE
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CMODEBASE_ORIGINAL_GETTYPE_PASS26
#include "engine/CThingAICreature.h"
#include "engine/CThingBuilding.h"
#include "engine/CTCVillage.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/ThingAlive.h"
#pragma optimize("y", off)
#pragma optimize("s", on)

bool CTCVillage::HomeUsersAreAsleep(CThingBuilding* home)
{
    bool usersFound = false;
    for (std::list<CIntelligentPointer<CThingAICreature> >::iterator it = VillagePeople.begin(); it != VillagePeople.end(); ++it) {
        CIntelligentPointer<CThingAICreature>& person = *it;
        if (IS_THING_ALIVE(person)) {
            if (person->GetHomeBuilding() == home) {
                usersFound = true;
                CTCCreatureModeManager* modes;
                person->GetTC(&modes);
                if (modes->GetCurrentMode().GetType() != NCreatureMode::MODE_SLEEP_BED)
                    return false;
            }
        }
    }
    return usersFound;
}
