// std::_List_base<CIntelligentPointer<CThingAICreature> >::_List_base(const allocator&) -- STLport list base constructor: makes the header node, linked to itself
// Leaf: ??0?$_List_base@V?$CIntelligentPointer@VCThingAICreature@@@@V?$allocator@V?$CIntelligentPointer@VCThingAICreature@@@@@std@@@std@@QAE@ABV?$allocator@V?$CIntelligentPointer@VCThingAICreature@@@@@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00512870, 32 bytes, thiscall, `ret 4`, compiled for speed like 0x004B8920; the node is 0x10 bytes.
// Type: CTCVillage::VillagePeople (Ego_r.pdb), built by that class's constructor 0x0065B400.
// Identity: VC7.1 expands the constructor of the list there and calls this one, as it does for 0x004B8920.
//   The name is STLport's; the PDB builds use another library, which has no _List_base.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
class CThing; class CThingAICreature;
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
template std::_List_base<CIntelligentPointer<CThingAICreature> , std::allocator<CIntelligentPointer<CThingAICreature> > >::_List_base(const std::allocator<CIntelligentPointer<CThingAICreature> >&);
