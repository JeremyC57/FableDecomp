// CGroundNavigatorExternalInterface::PeekNavigatorOrientation() const -- the creature's facing vector reduced to X / Y and normalised; returned by value
// Leaf: ?PeekNavigatorOrientation@CGroundNavigatorExternalInterface@@UBE?AVC2DVector@@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006CDA50, 64 bytes, `ret 4`.
// Vtable: CGroundNavigatorExternalInterface 0x0125EC9C (RTTI), slot 7; Ego_r.pdb and FableWin.pdb have the name.
// Callees: CTCPhysicsBase::GetFacingVector() const by virtual slot 70 (+0x118, C3DVector by hidden pointer) on CThing::PhysicsTC (+0x60),
//   C2DVector::Normalise 0x00A14540 (on the local).
// Shape: a 0x14 frame (the 2D local at +0, the 3D temporary at +8), the 2D copy from the 3D temporary through integer moves, the result
//   copied out X through the FPU and Y as a word.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DVECTOR_FROM3D
#define FABLE_RETAIL_C2DVECTOR_NORMALISE
#define FABLE_RETAIL_CGROUNDNAVIGATOREXTERNALINTERFACE_VIRTUAL_MODEL
#include "engine/C2DVector.h"
#include "engine/C3DVector.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CGroundNavigatorExternalInterface.h"
#include "engine/CTCPhysicsBase.h"

C2DVector CGroundNavigatorExternalInterface::PeekNavigatorOrientation() const
{
    C2DVector direction(Creature->GetPhysicsTC()->GetFacingVector());
    direction.Normalise();
    return direction;
}
