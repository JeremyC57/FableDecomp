// public: __thiscall std::_Deque_base<class CCrimeWaitingForBribe, class std::allocator<class CCrimeWaitingForBribe>>::~_Deque_base<class CCrimeWaitingForBribe, class std::allocator<class CCrimeWaitingForBribe>>(void)
// Leaf: ??1?$_Deque_base@VCCrimeWaitingForBribe@@V?$allocator@VCCrimeWaitingForBribe@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007B3FA0.
// Name: dtor_007b3fa0 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (dtor) says what the body does. descriptive_names.tsv basis generated:link-only:template=_Deque_base::~_Deque_base; later evidence replaces it.
//   The body is an instance of _Deque_base<T>::~_Deque_base (masked bytes equal to its named rows); T not determinable.
//   The class token T is a pre-existing stand-in, kept because renaming it would move other symbols.
// FreeBuffer — hand the buffer back to the owner, then release it through the engine
// free helper (0xbfea14). __fastcall this=ecx, no args. The second `this->m20` read is
// faithful: the member call may clear it.
#define FABLE_RETAIL_STLP_VECTOR_C
#include "engine/CCrimeWaitingForBribe.h"
#include "stlport/fable_deque.h"
namespace std {
template <> void _Deque_base<CCrimeWaitingForBribe, allocator<CCrimeWaitingForBribe> >::_M_destroy_nodes(CCrimeWaitingForBribe**, CCrimeWaitingForBribe**);   // 0x007B3B50
template _Deque_base<CCrimeWaitingForBribe, allocator<CCrimeWaitingForBribe> >::~_Deque_base();
}
