// CTCPhysicsNavigator::ApplyControlledImpulse(const C3DVector& impulse) -- AdditionalImpulse += impulse
// Leaf: ?ApplyControlledImpulse@CTCPhysicsNavigator@@UAEXABVC3DVector@@@Z
// Name: slot 81 of the class table 0x01266314, Ego_r.pdb and FableWin.pdb.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00726780, 51 bytes. No callees.
// Shape: the inline C3DVector::operator+= (X member first, Y and Z argument first is the compiler's own operand choice).
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPHYSICSSTANDARD
#define FABLE_RETAIL_CTCPHYSICSNAVIGATOR
#define FABLE_RETAIL_CTCPHYSICSNAVIGATOR_VTABLE
#include "engine/CTCPhysicsNavigator.h"

void CTCPhysicsNavigator::ApplyControlledImpulse(const C3DVector& impulse)
{
    AdditionalImpulse += impulse;
}
