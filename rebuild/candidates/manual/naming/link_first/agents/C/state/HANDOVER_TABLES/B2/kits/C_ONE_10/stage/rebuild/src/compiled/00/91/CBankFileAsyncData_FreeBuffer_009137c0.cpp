// std::_Deque_base<CBezierCurve>::~_Deque_base() -- the blocks of the nodes, then the map
// Leaf: ??1?$_Deque_base@VCBezierCurve@@V?$allocator@VCBezierCurve@@@std@@@std@@QAE@XZ
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (dtor) says what the body does. descriptive_names.tsv basis generated:link-only:template=_Deque_base::~_Deque_base; later evidence replaces it.
//   The body is an instance of _Deque_base<T>::~_Deque_base (masked bytes equal to its named rows); T not determinable.
//   Neighbour (not a witness, B batch 3 / Q2): 009137f0 agree_std _Deque_base<class CBezierCurve, class std::allocator<class CBezierC.
//   The class token T is a pre-existing stand-in, kept because renaming it would move other symbols.
// FreeBuffer — hand the buffer back to the owner, then release it through the engine
// free helper (0xbfea14). __fastcall this=ecx, no args. The second `this->m20` read is
// faithful: the member call may clear it.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009137C0.
#define FABLE_RETAIL_C2DVECTOR
#include "engine/CBezierCurve.h"
#include "stlport/fable_deque.h"
template std::_Deque_base<CBezierCurve, std::allocator<CBezierCurve> >::~_Deque_base();
