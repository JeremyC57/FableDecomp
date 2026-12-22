// std::list<CIntelligentPointer<CThing> >::~list() -- STLport list destructor with ~_List_base expanded in it: clear() out of line (0x004B8050), then free the header node
// Leaf: ??1?$list@V?$CIntelligentPointer@VCThing@@@@V?$allocator@V?$CIntelligentPointer@VCThing@@@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004B96F0, 25 bytes, thiscall, plain `ret`; speed-mode TU.
// Identity: by elimination. 0x004B8940 has the same code and the same clear callee 0x004B8050; retail keeps both, so they are two functions, and
//   0x004B8940 is ~_List_base (see that row). All four retail calls of this one (0x006AF086, 0x006D58FE, 0x0094491E, 0x00944930) come from
//   speed-mode code that destroys a list<CIntelligentPointer<CThing> > (two Ego_r.pdb members, one local copy of such a list), so it is the other
//   destructor of that list, ~list. The body is the shared header's ordinary `~list() { }`. The bytes alone do not separate the two names.
// B_LISTSWAP_1 (2026-12-22): was a row-local std::list_T_004b96f0 with an unknown element type.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#include "stlport/fable_containers.h"
class CThing;
template std::list<CIntelligentPointer<CThing>, std::allocator<CIntelligentPointer<CThing> > >::~list();
