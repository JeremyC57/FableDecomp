// std::uninitialized_fill_n(CAbilityTrackLevelDef* __first, unsigned int __n, const CAbilityTrackLevelDef& __x) -- construct n copies of x in raw slots, return the end
// Leaf: ??$uninitialized_fill_n@PAVCAbilityTrackLevelDef@@IV1@@std@@YIPAVCAbilityTrackLevelDef@@PAV1@IABV1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00478EBC, 38 bytes, `__fastcall` (first ecx, n edx, x on the stack), `ret 4` (size-optimised module).
// Callee: CAbilityTrackLevelDef's copy constructor 0x004787F6; 72-byte stride = sizeof(CAbilityTrackLevelDef).
// Shape: as the landed row 0x0046C16A: STLport `return __uninitialized_fill_n(__first, __n, __x, __false_type());` with the loop inline.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CABILITYTRACKLEVELDEF_VIRTUALS
#define FABLE_RETAIL_CABILITYTRACKLEVELDEF_COPY_CTOR_DECL
#include "fable_compiler.h"
#include "engine/CAbilityTrackLevelDef.h"
#pragma optimize("s", on)
inline void* __cdecl operator new(unsigned int, void* p) { return p; }
namespace std {
struct __false_type { __false_type() { } };
template <class _T1, class _T2> FABLE_FORCEINLINE void _Construct(_T1* __p, const _T2& __val) { new (__p) _T1(__val); }
template <class _ForwardIter, class _Size, class _Tp>
FABLE_FORCEINLINE _ForwardIter __uninitialized_fill_n(_ForwardIter __first, _Size __n, const _Tp& __x, const __false_type&)
{
    _ForwardIter __cur = __first;
    for (; __n > 0; --__n, ++__cur)
        _Construct(&*__cur, __x);
    return __cur;
}
template <class _ForwardIter, class _Size, class _Tp>
_ForwardIter __fastcall uninitialized_fill_n(_ForwardIter __first, _Size __n, const _Tp& __x)
{
    return __uninitialized_fill_n(__first, __n, __x, __false_type());
}
template CAbilityTrackLevelDef* __fastcall uninitialized_fill_n<CAbilityTrackLevelDef*, unsigned int, CAbilityTrackLevelDef>(CAbilityTrackLevelDef*, unsigned int, const CAbilityTrackLevelDef&);
}
