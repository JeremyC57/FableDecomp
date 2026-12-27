// NThingShot::CTCShotDefinitionTearInGround::InitMovement() -- with a live target: starts two units towards it on the ground, moves along it at the definition's
//   speed per frame, gets the hit-on-collision component
// Leaf: ?InitMovement@CTCShotDefinitionTearInGround@NThingShot@@MAEXXZ
// Retail: Fable.exe 0x007BC8FC, 308 bytes. Slot 33 of the class table 0x0123CF9C (CTCShotDefinitionTearInGround).
// Name: Ego_r.pdb and FableWin.pdb.
// Calls: CBaseIntelligentPointer::GetPItem 0x00A01B50, IS_THING_ALIVE 0x00436380, NThingShot::GetCreatureFireAtPos 0x007BEDF0, C3DVector::AccurateNormalise
//   0x00A14440, CTCBase::GetWorldMap 0x00686D30, CWorldMap::GetGroundSizeZAt 0x0063A300, CTCPhysicsBase::SetVelocity 0x0066F9B0, CCharString::CCharString
//   0x0099EBF0, CThing::AddTC 0x004C9D60, CCharString::~CCharString 0x0099EAE0.
// The speed per frame is a named local: without the name the compiler loads ParentThing before the string's address in the AddTC call.
#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPHYSICSBASE_SETVELOCITY_OUTOFLINE
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#include "engine/NThingShot_CTCShotDefinitionTearInGround.h"
#include "engine/CThing.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CWorldMap.h"
#include "engine/CMainGameComponent.h"
#include "engine/NThingShotHelpers.h"
#pragma optimize("s", on)

template <class T> bool FABLE_FASTCALL IS_THING_ALIVE(const T& thing);   // 0x00436380

void NThingShot::CTCShotDefinitionTearInGround::InitMovement()
{
    if (!IS_THING_ALIVE(GetPTargetThing()))
        return;
    CTCPhysicsBase* physics = ParentThing->GetPhysicsTC();
    C3DVector direction = GetCreatureFireAtPos(*GetPTargetThing()) - physics->GetPosition();
    direction.Z = 0.0f;
    direction.AccurateNormalise();
    C3DVector ground = physics->GetPosition();
    ground.Z = GetWorldMap().GetGroundSizeZAt(ground);
    physics->ResetPosition(direction * 2.0f + ground);
    const float speed = GetShotDef().Speed / CMainGameComponent::GetConstantFPS();
    physics->SetVelocity(direction * speed);
    physics->SetInteractionFlags(0x14);
    ParentThing->AddTC("CTCHitOnCollision", false, 0);
    UpdateMovement();
}
