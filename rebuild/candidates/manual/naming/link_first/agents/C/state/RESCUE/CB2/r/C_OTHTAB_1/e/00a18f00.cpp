// CNavigatorFlyer::MoveToNavLineOfSightProximity(...) -- the same as MoveToPosProximity: a jump through slot 4 with the arguments in place
// Leaf: ?MoveToNavLineOfSightProximity@CNavigatorFlyer@@UAE?AW4ENavigatorReturn@@ABVC3DVector@@0MMAAV3@_N22222M@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A18F00, slot 5 of the class table 0x0129CB54.
#define FABLE_RETAIL_CNAVIGATORBASE
#define FABLE_RETAIL_CNAVIGATORFLYER
#include "engine/C2DVector.h"
#include "stlport/fable_containers.h"
#include "engine/CNavigatorFlyer.h"

ENavigatorReturn CNavigatorFlyer::MoveToNavLineOfSightProximity(const C3DVector& current_pos, const C3DVector& destination, float speed, float proximity, C3DVector& new_pos, bool b0, bool b1, bool b2, bool b3, bool b4, bool b5, float f)
{
    return MoveToPosProximity(current_pos, destination, speed, proximity, new_pos, b0, b1, b2, b3, b4, b5, f);
}
