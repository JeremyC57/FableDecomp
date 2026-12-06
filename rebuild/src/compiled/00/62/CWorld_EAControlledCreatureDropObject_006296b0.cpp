// CWorld::EAControlledCreatureDropObject(const CGameEvent* event) -- if the event's player controls a live creature, sets it an action that
// throws the game object it carries along its normalised facing direction
// Leaf: ?EAControlledCreatureDropObject@CWorld@@QAEXPBVCGameEvent@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006296B0, 254 bytes, `ret 4`. Speed TU (the CWorld EA handlers); the form of the landed siblings
//   CWorld::EAControlledCreatureTalk 0x0062A920 / EAControlledCreatureLearnExpression 0x0062A9C0.
// Name: Ego_r.pdb / FableWin.pdb ?EAControlledCreatureDropObject@CWorld@@QAEXPBVCGameEvent@@@Z (engine/CWorld.h EVENTACTIONS).
// Callees: CWorld::GetPlayer 0x0049D850, CPlayer::GetPControlledCreature 0x00487DC0, the inline IsDead (+0x91 bit 0), CThing::GetPhysicsTC
//   (PhysicsTC +0x60) -> CTCPhysicsBase slot 70 GetFacingVector() const (+0x118, hidden result), the inline C3DVector::Normalise
//   ((X*X)+(Y*Y)+(Z*Z): VC7.1 schedules Z*Z first, as retail; GFFastOneOverSqrt expanded: 0x17C exponent, the 128-entry table 0x013CE558, one Newton step 3.0f / 0.5f),
//   ??0CCreatureAction_ThrowGameObject@@QAE@AAVCThingCreatureBase@@ABVC3DVector@@@Z 0x0062D890 (Ego_r + FableWin; engine/CCreatureAction_ThrowGameObject.h),
//   CThingCreatureBase::SetCurrentAction 0x006644F0, then the temporary's implicit destructor inline: ~CCreatureActionBase 0x00693EF0 (sizeof 0xB4).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CGAMEEVENT_DATAPACKAGE
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_EVENTACTIONS
#define FABLE_RETAIL_CWORLD_EVENTDISPATCH
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_NORMALISE_PAREN_SQUARES_XYZ
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCreatureAction_ThrowGameObject.h"
#include "engine/EPlayerMode.h"
#include "engine/CGameEvent.h"
#include "engine/CPlayer.h"
#include "engine/CWorld.h"

void CWorld::EAControlledCreatureDropObject(const CGameEvent* event)
{
    CThingPlayerCreature* creature = GetPlayer(event->GetPlayerNumber())->GetPControlledCreature();
    if (creature && !creature->IsDead()) {
        C3DVector force = creature->GetPhysicsTC()->GetFacingVector();
        force.Normalise();
        creature->SetCurrentAction(CCreatureAction_ThrowGameObject(*creature, force));
    }
}