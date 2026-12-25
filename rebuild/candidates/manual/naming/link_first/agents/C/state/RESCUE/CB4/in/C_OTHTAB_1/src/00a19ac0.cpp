// CNavigatorBase::CreateLineList(...) -- empty in the base class
// Leaf: ?CreateLineList@CNavigatorBase@@UAEXAAV?$vector@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A19AC0, slot 17 of the class tables 0x0129D4A4 and 0x0129CB54.
#define FABLE_RETAIL_CNAVIGATORBASE
#include "engine/C3DVector.h"
#include "stlport/fable_containers.h"
#include "engine/CNavigatorBase.h"

void CNavigatorBase::CreateLineList(std::vector<C3DVector, std::allocator<C3DVector> >&)
{
}
