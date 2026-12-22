// std::_List_base<CIntelligentPointer<CThing> >::~_List_base() -- STLport list base destructor: clear() out of line (0x004B8050), then free the header node
// Leaf: ??1?$_List_base@V?$CIntelligentPointer@VCThing@@@@V?$allocator@V?$CIntelligentPointer@VCThing@@@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004B8940, 25 bytes, thiscall, plain `ret`.
// Identity: one of two byte-identical bodies over the same clear callee 0x004B8050; the other is ~list 0x004B96F0. All 13 retail calls of this one
//   come from size-mode code that destroys a list<CIntelligentPointer<CThing> > member (Ego_r.pdb layouts). There VC7.1 expands STLport's
//   `~list() { }` and calls ~_List_base: every size-mode caller matches retail with the shared header's ordinary inline bodies and that call.
//   If ~list were called instead, its size-mode copy would be a 5-byte `jmp ~_List_base`, as 0x0042B6D2 is for 0x0042ABCA.
//   The name is STLport's; the PDB builds use Dinkumware, which has no _List_base.
// B_LISTSWAP_1 (2026-12-22): respelt from ~list<CIntelligentPointer<CThing> >, which is 0x004B96F0.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#include "stlport/fable_containers.h"
class CThing;
template std::_List_base<CIntelligentPointer<CThing>, std::allocator<CIntelligentPointer<CThing> > >::~_List_base();
