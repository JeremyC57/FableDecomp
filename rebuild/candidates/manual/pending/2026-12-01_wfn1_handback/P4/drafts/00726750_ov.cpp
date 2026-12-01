// CTCPhysicsNavigator::SetPosition(const C3DVector& position) -- the base CTCPhysicsBase::SetPosition, then the navigation target follows the new position
// Leaf: ?SetPosition@CTCPhysicsNavigator@@UAEXABVC3DVector@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00726750, thiscall, `ret 4`.
// WN1D probe (wfn1 P4, 2026-12-01; overlay ov/6750): identity: slot 30 of CTCPhysicsNavigator's vtable 0x01266314 holds this body
//   (rtti-vtables-full.tsv; the CTCPhysicsBase / CTCPhysicsStandard / CTCPhysicsControlled / CTCPhysicsRigidBody tables hold 0x006B0C10
//   ?SetPosition@CTCPhysicsBase@@UAEXABVC3DVector@@@Z there); Ego_r + FableWin ?SetPosition@CTCPhysicsNavigator@@UAEXABVC3DVector@@@Z.
//   Was the free __fastcall stand-in ?CTCPhysicsNavigator_SetPosition@@YIXPAXHPBUVec3@@@Z; the store at +0x89 is PositionToNavigateTo.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPHYSICSSTANDARD
#define FABLE_RETAIL_CTCPHYSICSNAVIGATOR
#define FABLE_RETAIL_CTCPHYSICSNAVIGATOR_SETPOSITION
#include "engine/ETCInterfaceType.h"
#include "engine/CTCPhysicsNavigator.h"
void CTCPhysicsNavigator::SetPosition(const C3DVector& position)
{
    CTCPhysicsBase::SetPosition(position);
    PositionToNavigateTo = position;
}
