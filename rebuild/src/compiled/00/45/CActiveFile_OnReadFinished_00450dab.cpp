// std::_List_base<COpinionTransientOffset, std::allocator<COpinionTransientOffset> >::~_List_base() -- clear (out of line 0x00450855), then free the sentinel node
// Leaf: ??1?$_List_base@VCOpinionTransientOffset@@V?$allocator@VCOpinionTransientOffset@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00450DAB, 23 bytes, thiscall; size TU
// Identity: Ego_r.pdb COpinionDeedEffectsDef::Effects and CTCCreatureOpinionOfHero, list<COpinionTransientOffset>; ~COpinionDeedEffectsDef 0x00456DC0, 0x004792CF and 0x006866F0 call it.
//   The 5-byte jump 0x0045166A to this address is ~list (LISTDTOR), so the body is ~_List_base.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#include "stlport/fable_containers.h"
class COpinionTransientOffset;
template std::_List_base<COpinionTransientOffset, std::allocator<COpinionTransientOffset> >::~_List_base();
