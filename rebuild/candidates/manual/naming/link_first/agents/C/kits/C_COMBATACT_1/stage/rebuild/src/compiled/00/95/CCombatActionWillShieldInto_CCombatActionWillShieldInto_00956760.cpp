// CCombatAction_WillShieldInto::CCombatAction_WillShieldInto(CThingCreatureBase& creature, float shield_up_time, float shield_health) -- a combat action of priority 150 with the sound pair SWORD_SWING, then the two values of the shield
// Leaf: ??0CCombatAction_WillShieldInto@@QAE@AAVCThingCreatureBase@@MM@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00956760, 102 bytes.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: CCharString::CCharString 0x0099EBF0, CCombatActionBase::GetSoundPair 0x008561A0, CCombatActionBase::CCombatActionBase 0x00858030,
//   CCharString::~CCharString 0x0099EAE0.
// Class table: 0x0129461C.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_MAZE_DEFENSIVE_MELEE_PASS27
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_COPYCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_FRAMEUPDATE
#define FABLE_RETAIL_CCOMBATACTIONBASE_INITIALISE
#define FABLE_RETAIL_CCOMBATACTIONBASE_FINISHACTION
#define FABLE_RETAIL_CCOMBATACTIONBASE_ONANIMATIONLOADED
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_OWN_VIRTUALS
#define FABLE_RETAIL_CCOMBATACTIONBASE_SOUNDCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_TARGETCTOR
#define FABLE_RETAIL_VT_CCOMBATACTION_WILLSHIELDINTO
#include "fable_string.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/C3DVector.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatAction_WillShieldInto.h"

CCombatAction_WillShieldInto::CCombatAction_WillShieldInto(CThingCreatureBase& creature, float shield_up_time, float shield_health)
    : CCombatActionBase(creature, 150, GetSoundPair(creature, "SWORD_SWING")), ShieldUpTime(shield_up_time), ShieldHealth(shield_health)
{
}
