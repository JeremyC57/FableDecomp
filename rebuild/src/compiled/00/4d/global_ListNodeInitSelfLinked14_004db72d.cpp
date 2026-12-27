// std::_List_base<std::pair<CIntelligentPointer<CThing>, long> >::_List_base(const allocator&) -- STLport list base constructor: makes the header node, linked to itself
// Leaf: ??0?$_List_base@U?$pair@V?$CIntelligentPointer@VCThing@@@@J@std@@V?$allocator@U?$pair@V?$CIntelligentPointer@VCThing@@@@J@std@@@2@@std@@QAE@ABV?$allocator@U?$pair@V?$CIntelligentPointer@VCThing@@@@J@std@@@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DB72D, 27 bytes, thiscall, `ret 4`, compiled for size; the node is 0x14 bytes.
// Type: CTCDExplosiveTrail::ComponentTraps (Ego_r.pdb), built by that class's constructor 0x004E3401.
// Identity: the constructor of list<pair<CIntelligentPointer<CThing>, long> > stands at 0x004E1B46 and calls this one; no code calls that one, VC7.1 expands it in 0x004E3401.
//   The name is STLport's; the PDB builds use another library, which has no _List_base.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
class CThing;
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
#pragma optimize("s", on)
template std::_List_base<std::pair<CIntelligentPointer<CThing>, long> , std::allocator<std::pair<CIntelligentPointer<CThing>, long> > >::_List_base(const std::allocator<std::pair<CIntelligentPointer<CThing>, long> >&);
