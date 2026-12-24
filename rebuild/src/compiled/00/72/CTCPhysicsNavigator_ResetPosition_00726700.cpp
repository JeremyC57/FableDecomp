// CTCPhysicsNavigator::ResetPosition(const C3DVector&) -- the base function, then the target of the navigation and the forced position become the same
// Leaf: ?ResetPosition@CTCPhysicsNavigator@@UAEXABVC3DVector@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00726700, 79 bytes, thiscall; slot 31 of the class table 0x01266314.
// Name: Ego_r.pdb and FableWin.pdb. The row had a derived class of its own.
// Callee: CTCPhysicsBase::ResetPosition @ 0x006B01D0 (CTCPhysicsStandard does not override it).
// Shape: two whole-vector assignments from the argument kept in edi; the bit cleared as `mov al ; and al,0FEh ; mov`.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPHYSICSSTANDARD
#define FABLE_RETAIL_CTCPHYSICSNAVIGATOR
#define FABLE_RETAIL_CTCPHYSICSNAVIGATOR_VTABLE
#include "engine/CTCPhysicsNavigator.h"

void CTCPhysicsNavigator::ResetPosition(const C3DVector& pos)
{
    CTCPhysicsBase::ResetPosition(pos);
    PositionToNavigateTo = pos;
    ForcedMoveToPos = pos;
    ForcedMoveToPosSet = false;
}
