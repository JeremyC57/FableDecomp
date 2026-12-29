// CThingBuilding::LockAllDoors(bool lock, bool immediately) -- walks the building's door list and opens or closes
// (locks) every live door thing whose door component is lockable by its owner; a door the main player is standing near is
// left alone (unless the player is inside this building), and a closing door that would block the player stays open
// Leaf: ?LockAllDoors@CThingBuilding@@QAEX_N0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0082DB00, 641 bytes, `ret 8`. Names: Ego_r.pdb and FableWin.pdb.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_MINUS_SQUARED_SUM
#define FABLE_RETAIL_CTHINGBUILDING
#define FABLE_RETAIL_CTCTHINGOWNER
#define FABLE_RETAIL_CTCDOOR
#define FABLE_RETAIL_CTCDOOR_ISLOCKABLEBYOWNER_DECL
#define FABLE_RETAIL_CTCDOOR_SCRIPTTRIGGEROPEN
#define FABLE_RETAIL_CTCDOOR_ISOPEN
#define FABLE_RETAIL_CTCSWITCHABLENAVIGATION_WOULDBLOCKPOS
#define FABLE_RETAIL_PLAYER
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CTCThingOwner.h"
#include "engine/CTCDoor.h"
#include "engine/CTCSwitchableNavigation.h"
#include "engine/CTCVolumeContainmentTracker.h"
#include "engine/CPlayerManager.h"
#include "engine/CPlayer.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CThingBuilding.h"

extern const float G_DoorPlayerRadiusSq;             // 0x0125D108

void CThingBuilding::LockAllDoors(bool lock, bool immediately)
{
    CTCThingOwner* ptc_owner;
    if (GetTC(TCI_THING_OWNER, &ptc_owner)) {
        std::list<CIntelligentPointer<CThing> >& doors = ptc_owner->GetObjectList();
        for (std::list<CIntelligentPointer<CThing> >::iterator it = doors.begin(); it != doors.end(); ++it) {
            const CIntelligentPointer<CThing>& door = *it;
            CTCDoor* ptc_door;
            if (door.Get() && !door.Get()->IsDead() && door.Get() && !door.Get()->IsDead() && door.Get()->GetTC(TCI_DOOR, &ptc_door)) {
                if (!ptc_door->IsLockableByOwner())
                    continue;
                const CThingCreatureBase* hero = PeekPlayerManager().GetMainPlayer().PeekPControlledCreature();
                if (hero && !hero->IsDead() && lock && ptc_door->Jammed) {
                    if ((hero->GetPos() - door.Get()->GetPos()).GetSquaredMagnitude() < G_DoorPlayerRadiusSq)
                        continue;
                    const CTCVolumeContainmentTracker* ptc_tracker;
                    if (hero->PeekTC(TCI_VOLUME_CONTAINMENT_TRACKER, &ptc_tracker) && ptc_tracker->GetPThingInside() == this)
                        continue;
                    ptc_door->Jammed = 0;
                }
                if (!ptc_door->IsClosed() && lock && immediately) {
                    CThingCreatureBase* player = GetPlayerManager().GetMainPlayer().GetPControlledCreature();
                    CTCSwitchableNavigation* ptc_navigation;
                    if (door.Get()->GetTC(TCI_SWITCHABLE_NAVIGATION, &ptc_navigation) && ptc_navigation->WouldBlockPos(player->GetPos()))
                        continue;
                }
                ptc_door->ScriptTriggerOpen(!lock);
            }
        }
    }
}
