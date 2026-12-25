// CNavigatorFlyer::CalculateRouteFromTo(...) -- empty: a flyer needs no route
// Leaf: ?CalculateRouteFromTo@CNavigatorFlyer@@UAEXABVC3DVector@@0AAV?$vector@U?$pair@VC2DVector@@E@std@@V?$allocator@U?$pair@VC2DVector@@E@std@@@2@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A18F20, slot 14 of the class table 0x0129CB54.
#define FABLE_RETAIL_CNAVIGATORBASE
#define FABLE_RETAIL_CNAVIGATORFLYER
#include "engine/C2DVector.h"
#include "stlport/fable_containers.h"
#include "engine/CNavigatorFlyer.h"

void CNavigatorFlyer::CalculateRouteFromTo(const C3DVector&, const C3DVector&, std::vector<std::pair<C2DVector, unsigned char>, std::allocator<std::pair<C2DVector, unsigned char> > >&)
{
}
