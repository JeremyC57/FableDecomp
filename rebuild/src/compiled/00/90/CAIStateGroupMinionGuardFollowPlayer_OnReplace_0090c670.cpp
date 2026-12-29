// CAIStateGroup_MinionGuardFollowPlayer::OnReplace() -- the guard stops following the player: the village forgets him and may send the next one after the snoop time (day or night) of its definition
// Leaf: ?OnReplace@CAIStateGroup_MinionGuardFollowPlayer@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0090C670, 249 bytes, thiscall, slot 10 of the class table.
// Callees: CTCVillageMember::GetPVillage 0x007EE540, CTCVillage::IsNightTime 0x00658D07, CAIStateGroupBase::GetWorld 0x008FCFC0, CWorld::GetFrame 0x0049D870; the
//   assignment to the packed CIntelligentPointer<CThingAICreature> at +0xBD (0x00A01B10, 0x00A01B90, 0x00A01B50, 0x00A01C10) is expanded, as is GetTC(&member).
// Model: the shared headers. FABLE_RETAIL_CTCVILLAGE_GUARDFOLLOW_TYPED / _SET_BODY of engine/CTCVillage.h give the typed member and the body of
//   SetGuardFollowingPlayer, which retail expands here (its own copy is 0x0090C780).
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_TRESPASSER_CREATURE_POINTER_OWNER_PASS32   // ??_G 0x004D6931 is size code
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_GOTOBED_WORLD
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CWORLD
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CWorld.h"
#include "engine/CDefPointer.h"
#include "engine/CVillageDef.h"
#define FABLE_RETAIL_CTCVILLAGE
#define FABLE_RETAIL_CTCVILLAGE_ISNIGHTTIME
#define FABLE_RETAIL_CTCVILLAGE_TCI
#define FABLE_RETAIL_CTCVILLAGE_GUARDFOLLOW_TYPED
#define FABLE_RETAIL_CTCVILLAGE_GUARDFOLLOW_SET_BODY
#include "engine/CTCVillage.h"
#include "engine/CTCVillageMember.h"
#include "engine/CAIStateGroup_MinionGuardFollowPlayer.h"

void CAIStateGroup_MinionGuardFollowPlayer::OnReplace()
{
    CTCVillageMember* member;
    GetCreature().GetTC(&member);
    CTCVillage* village = member->GetPVillage();
    village->SetGuardFollowingPlayer(0);
    if (village->IsNightTime())
        village->SetNextFrameToFollowPlayer(GetWorld().GetFrame() + village->GetPDef()->FramesBetweenGuardSnoopNightShops);
    else
        village->SetNextFrameToFollowPlayer(GetWorld().GetFrame() + village->GetPDef()->FramesBetweenGuardSnoop);
}
