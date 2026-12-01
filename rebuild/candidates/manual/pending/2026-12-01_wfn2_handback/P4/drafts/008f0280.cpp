// std::__uninitialized_copy(Coin* first, Coin* last, Coin* result, const __false_type&) -- placement-copy [first, last) to result
// Leaf: ??$__uninitialized_copy@PAVCoin@@PAV1@@std@@YIPAVCoin@@PAV1@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008F0280, oracle length 46 bytes, __fastcall (first ecx, last edx; result and the tag on
//   the stack), `ret 8`, the end of the constructed range in eax.
// Identity (WN2D, 2026-12-01, wfn2 pool 4): STLport 4.6 `__uninitialized_copy(.., __false_type)` for vector<Coin>, the spelling the landed
//   _M_insert_overflow 0x008F0450 binds here (its remainder copy); the element is Ego_r.pdb Coin (engine/Coin.h, 0x3C bytes), copied by
//   the out-of-line ??0Coin@@QAE@ABV0@@Z 0x008EFF40. Replaces the made-up UninitCopy_CElement60_008eff40_008f0280 / CElement60_008eff40
//   stand-ins (one of 21 generated bodies). Form: the landed 0x0084ECD0 (row-local STLport template + explicit instantiation).
// Shape: the placement new's null test is the `test edi,edi`; increment order `add esi ; add edi`.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C2DVECTOR
#include "engine/Coin.h"
inline void* operator new(unsigned int, void* p) { return p; }
namespace std {
struct __false_type { __false_type() { } };
template <class _T1, class _T2> inline void _Construct(_T1* __p, const _T2& __val) { new (__p) _T1(__val); }
template <class _InputIter, class _ForwardIter>
_ForwardIter __fastcall __uninitialized_copy(_InputIter __first, _InputIter __last, _ForwardIter __result, const __false_type&)
{
    _ForwardIter __cur = __result;
    for (; __first != __last; ++__first, ++__cur)
        _Construct(&*__cur, *__first);
    return __cur;
}
template Coin* __fastcall __uninitialized_copy(Coin*, Coin*, Coin*, const __false_type&);
}
