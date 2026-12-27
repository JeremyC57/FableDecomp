// std::_List_base<CIntelligentPointer<CThing> >::_List_base(const allocator&) -- STLport list base constructor: makes the header node, linked to itself
// Leaf: ??0?$_List_base@V?$CIntelligentPointer@VCThing@@@@V?$allocator@V?$CIntelligentPointer@VCThing@@@@@std@@@std@@QAE@ABV?$allocator@V?$CIntelligentPointer@VCThing@@@@@1@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004B8920, 32 bytes, thiscall, `ret 4`.
// Identity: called only by code that is compiled for size and builds a list<CIntelligentPointer<CThing> > member (layouts of Ego_r.pdb). VC7.1 expands
//   STLport's list constructor there and calls this one. Its destructor is 0x004B8940.
//   The name is STLport's; the PDB builds use Dinkumware, which has no _List_base.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#include "stlport/fable_containers.h"
class CThing;
template std::_List_base<CIntelligentPointer<CThing>, std::allocator<CIntelligentPointer<CThing> > >::_List_base(const std::allocator<CIntelligentPointer<CThing> >&);
