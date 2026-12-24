// CAIStateGroup_MinionListenToStory::SitDown() -- pick a random sit animation through a sit filter, build a listen-sit mode named after the animation's group (wrapped in a counted pointer) and perform the sit-down action with it; true when the action finished
// Leaf: ?SitDown@CAIStateGroup_MinionListenToStory@@IAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0090F830, 390 bytes, plain `ret`.
// Callees: CThingCreatureBase::GetRandomAnimFromNameWithFilter @ 0x00662EF0 (the global sit name @ 0x013BB66C, a filter
//          object with vtable 0x0127261C / base 0x0122FFCC), operator new @ 0x00BFEA1A, CDefStringTable::GetString
//          @ 0x009D49B0 (the table @ 0x013CA828), CModeSitBase ctor @ 0x008D7CA0 (two vtables 0x01267BBC / 0x01267568),
//          CCharString default ctor @ 0x0099E4B0 / operator= @ 0x0099EFB0 / dtor @ 0x0099EAE0, the name hash @ 0x004014A0
//          (__fastcall), the counted pointer's deleter @ 0x008AA810, CAIStateGroupBase::IsStopping @ 0x008FD010,
//          CCreatureAction_SitDown ctor @ 0x008AB9D0 / dtor @ 0x008ABAA0, AIAction_PerformAction @ 0x0097D8B0,
//          operator delete @ 0x00BFE9BC.
// Shape: `new CModeSitFloor(GetCreature(), anim.GroupName)`: the group name converts through CDefString's inline operator CCharString (the
//          conditional temporary's flag is set after the call); CModeSitFloor's constructor is expanded here (base constructor, then the
//          CAnimFilterOfGroup member at +0x2c: string assign, CRC over the group name); the counted pointer converts to
//          CCountedPointer<CModeSitBase> and goes by value to the action's constructor.
// Objects: 0x013BB66C SIT_ON_FLOOR_ANIM_NAME (Ego_r.pdb + FableWin.pdb, anonymous namespace; initializer 0x01221880).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_ANIMFILTER
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTION_SITDOWN
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CDEFSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CANIMFILTEROFGROUP_INLINE_CTOR
#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27
#define FABLE_RETAIL_NCREATUREMODE_CMODESITFLOOR_INLINE_CTOR
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_CREATURE_REFERENCE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_PERFORMACTION_NOWAIT
#define FABLE_RETAIL_MINION_LISTEN_STORY_PASS29
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#include "engine/EAIAction.h"
#include "engine/CThingAICreature.h"
#include "engine/NCreatureMode_CModeSitFloor.h"
#include "engine/CAnimationEntry.h"
#include "engine/CAnimFilterAnyGroup.h"
#include "engine/CCreatureAction_SitDown.h"
#include "engine/CAIStateGroup_MinionListenToStory.h"
#include "engine/CAIBrain.h"
namespace { extern CCharString SIT_ON_FLOOR_ANIM_NAME; }               // 0x013BB66C

bool CAIStateGroup_MinionListenToStory::SitDown()
{
    const CAnimationEntry& anim = GetCreature().GetRandomAnimFromNameWithFilter(SIT_ON_FLOOR_ANIM_NAME, CAnimFilterAnyGroup());
    CCountedPointer<NCreatureMode::CModeSitFloor> mode(new NCreatureMode::CModeSitFloor(GetCreature(), anim.GroupName));
    if (IsStopping())
        return false;
    if (AIAction_PerformAction(CCreatureAction_SitDown(GetCreature(), anim, mode)) != 2)
        return false;
    return true;
}
