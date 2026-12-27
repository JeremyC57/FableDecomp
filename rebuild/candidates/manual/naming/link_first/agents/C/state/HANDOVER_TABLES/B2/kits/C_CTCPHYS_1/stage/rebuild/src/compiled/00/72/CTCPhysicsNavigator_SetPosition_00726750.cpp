// CTCPhysicsNavigator::SetPosition(const C3DVector& pos) -- the base function, then the target of the navigation becomes the same
// Leaf: ?SetPosition@CTCPhysicsNavigator@@UAEXABVC3DVector@@@Z
// Name: slot 30 of the class table 0x01266314, Ego_r.pdb and FableWin.pdb.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00726750, 41 bytes. Callee: CTCPhysicsBase::SetPosition 0x006B0C10 (CTCPhysicsStandard does not override it).
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPHYSICSSTANDARD
#define FABLE_RETAIL_CTCPHYSICSNAVIGATOR
#define FABLE_RETAIL_CTCPHYSICSNAVIGATOR_VTABLE
#include "engine/CTCPhysicsNavigator.h"

void CTCPhysicsNavigator::SetPosition(const C3DVector& pos)
{
    CTCPhysicsBase::SetPosition(pos);
    PositionToNavigateTo = pos;
}
