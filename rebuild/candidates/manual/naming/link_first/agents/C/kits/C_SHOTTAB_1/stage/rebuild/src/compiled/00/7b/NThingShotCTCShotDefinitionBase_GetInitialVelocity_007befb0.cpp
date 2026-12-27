// NThingShot::CTCShotDefinitionBase::GetInitialVelocity() const -- the definition's speed per frame, varied by up to a fifth either way
// Leaf: ?GetInitialVelocity@CTCShotDefinitionBase@NThingShot@@IBEMXZ
// Retail: Fable.exe 0x007BEFB0, 63 bytes.
// Name: Ego_r.pdb and FableWin.pdb.
// Calls: CTCBase::GetWorld 0x00686A70, CWorld::GetWorldSeed 0x0049D810, GFFloatRandom 0x004978A0.
#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#include "engine/NThingShot_CTCShotDefinitionBase.h"
#include "engine/CWorld.h"
#include "engine/CMainGameComponent.h"
float __fastcall GFFloatRandom(float range, unsigned long* seed);   // 0x004978A0

float NThingShot::CTCShotDefinitionBase::GetInitialVelocity() const
{
    float speed = PShotDef->Speed / CMainGameComponent::GetConstantFPS();
    return ((0.5f - GFFloatRandom(1.0f, GetWorld().GetWorldSeed())) * 0.4f + 1.0f) * speed;
}
