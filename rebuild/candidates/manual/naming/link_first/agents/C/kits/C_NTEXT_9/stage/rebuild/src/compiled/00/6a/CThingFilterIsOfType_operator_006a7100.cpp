// CThingFilter_IsOfType::operator()(const CThing&) const -- true for a thing of the filter's class type.
// Leaf: ??RCThingFilter_IsOfType@@QBE_NABVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006A7100. Name: Ego_r.pdb and FableWin.pdb. Layout: CClass::Type, one byte at +0x10 of the thing.
#define FABLE_RETAIL_CTHING
#include "engine/CThing.h"
#include "engine/CThingFilter_IsOfType.h"

bool CThingFilter_IsOfType::operator()(const CThing& test_thing) const
{
    return test_thing.GetType() == Type;
}
