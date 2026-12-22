// CWorldMap::CThingFilterBase::operator()(const CThing&) const -- the default filter accepts every thing
// Leaf: ??RCThingFilterBase@CWorldMap@@UBE_NABVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0077C860, thiscall.
// Identity: slot 0 of the class's retail RTTI vftable 0x0126AF08; Ego_r.pdb and FableWin.pdb both list the method, and the class tables of both
//   donors hold it at the matching slot. The body has byte-identical twins elsewhere; the slot separates them.
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CWORLDMAP_HEIGHT_BELOW
#include "engine/CWorldMap.h"

// Emission harness, not retail: the body is inline in engine/CWorldMap.h; the smallest construction of the class makes this TU emit its vtable and with
// it the pick-any copy of the virtual.
namespace {
CWorldMap::CThingFilterBase* ReferenceThingFilterBaseVtable()
{
    return new CWorldMap::CThingFilterBase;
}
}
