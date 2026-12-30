// CAIStateGroup_MinionGuardFollowPlayer::IsStillValidInternal(bool) -- a guard goes on following the living player only while the player is inside a building of the guard's village: a trespassable building must be a shop, any other
//   must not be one and must have living spaces; the village's next follow frame must have come; a house of the player that is no shop does not count
// Leaf: ?IsStillValidInternal@CAIStateGroup_MinionGuardFollowPlayer@@MBE_N_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0090C2D0, 614 bytes, `ret 4` (virtual).
// Callees: CWorld::PeekMyPlayer 0x0049D9D0, CPlayer::GetPControlledCreature 0x00487DC0, CVectorMap::LowerBound 0x0040F020 (GetTC expanded: 0x75 on the player, 0x23, 0xBD and 0xD5), CBaseIntelligentPointer::GetPItem 0x00A01B50,
//   CTCVillageMember::GetPVillage 0x007EE540 (twice), CThingBuilding::PeekPSimDefinition 0x0082D2D0 (twice), CAIStateGroupBase::GetWorld 0x008FCFC0, CWorld::GetFrame 0x0049D870.
// Classes: the shared headers. The player's component 0x75 is CTCVolumeContainmentTracker (the thing he is inside), 0xBD CTCTrespassable, 0xD5 CTCBuyableHouse.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_SELFDELETING_POINTEE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_DELETES
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGBUILDING
#define FABLE_RETAIL_CTHINGBUILDING_PEEKSIMDEF
#define FABLE_RETAIL_CSIMBUILDINGDEF
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_GOTOBED_WORLD
#define FABLE_RETAIL_CAIBRAIN_CREATURE_REFERENCE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CTCVILLAGE
#define FABLE_RETAIL_CTCVOLUMECONTAINMENTTRACKER_UPDATE
#define FABLE_RETAIL_CTCTRESPASSABLE
#define FABLE_RETAIL_UPDATE_CURFEW_PASS29
#define FABLE_RETAIL_CTCBUYABLEHOUSE_WIFE
#define FABLE_RETAIL_CTCVILLAGE_CURFEW
#define FABLE_RETAIL_CTCBUYABLEHOUSE
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_PEEKMYPLAYER
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_SMART_POINTER_ACCESSORS
#define FABLE_RETAIL_CMAINGAMECOMPONENT_WORLD
#define FABLE_RETAIL_STLP_LIST
#include "fable_compiler.h"
#include "engine/CSimBuildingDef.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingBuilding.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CTCVillage.h"
#include "engine/CTCVillageMember.h"
#include "engine/CTCVolumeContainmentTracker.h"
#include "engine/CTCTrespassable.h"
#include "engine/CTCBuyableHouse.h"
#include "engine/CPlayer.h"
#include "engine/CWorld.h"
#include "engine/CMainGameComponent.h"
#include "engine/CAIBrain.h"
#include "engine/CAIStateGroup_MinionGuardFollowPlayer.h"

inline bool IS_THING_ALIVE(const CThing* thing)
{
    if (thing && !thing->IsDead())
        return true;
    return false;
}

bool CAIStateGroup_MinionGuardFollowPlayer::IsStillValidInternal(bool) const
{
    CThingPlayerCreature* player = CMainGameComponent::Get()->PeekWorld().PeekMyPlayer()->GetPControlledCreature();
    if (player && !player->IsDead()) {
        CTCVolumeContainmentTracker* inside;
        if (player->GetTC(TCI_VOLUME_CONTAINMENT_TRACKER, &inside) && IS_THING_ALIVE(inside->GetPThingInside())) {
            CThingBuilding* building = static_cast<CThingBuilding*>(inside->GetPThingInside());
            CTCVillageMember* member;
            if (building->GetType() == CThingBuilding::StatGetType() && PBrain->GetCreature().GetTC(TCI_VILLAGE_MEMBER, &member) && member->GetPVillage()) {
                const CTCVillage* village = member->GetPVillage();
                CTCTrespassable* trespassable;
                if (building->GetTC(TCI_TRESPASSABLE, &trespassable) && trespassable->GetTrespassable()) {
                    if (!building->HasTC(TCI_SHOP))
                        return false;
                } else {
                    if (building->HasTC(TCI_SHOP))
                        return false;
                    if (!building->PeekPSimDefinition().Get() || !building->PeekPSimDefinition()->LiveSpaces)
                        return false;
                }
                const CWorld& world = GetWorld();
                long next_frame = village->NextFrameToFollowPlayer;
                if (world.GetFrame() < next_frame)
                    return false;
                CTCBuyableHouse* house;
                if (building->GetTC(&house) && house->GetOwnedByPlayer() && !building->HasTC(TCI_SHOP))
                    return false;
                return true;
            }
        }
    }
    return false;
}
