// std::vector<CDateAndTime>::_M_fill_insert(CDateAndTime* position, size_t n, const CDateAndTime& x) -- STLport fill-insert of n copies of x: slide the tail inside the spare capacity, or grow through _M_insert_overflow
// Retail: Fable.exe (TLC, VC7.1) @ 0x0048608C, 224 bytes, `ret 0Ch`.
// Identity: callers are vector<CDateAndTime>::resize(n, x) (0x004861F7, call 0x00486234; its own caller resize(n)
// 0x0048623F builds the value with CDateAndTime::CDateAndTime 0x009E9AB0, and is called from CTCInGameMenu
// GetFileNameList and CFrontEndManager GetSavedGameNames) and a tail jump at 0x004861BE. Ego_r.pdb CDateAndTime is 28
// bytes (Year, Month, Day, Hour, Minute, Second, Millisecond) = the 7-dword record copied here; the earlier
// CDateAndTime label is 24 bytes in the PDB.
// Callees (all `__fastcall` STLport helpers, first in ecx, second in edx): __uninitialized_copy(first, last, result,
// const __false_type&) @ 0x0040DED0, __uninitialized_fill_n(first, n, x, const __false_type&) @ 0x0040DF00,
// __copy_backward(first, last, result, const random_access_iterator_tag&, int*) @ 0x00485372, fill(first, last,
// x) @ 0x0048521A (all landed); vector::_M_insert_overflow(position, x, const __false_type&, n, atend) @ 0x004125A0.
// Shape: the `_M_fill_insert` of stlport/fable_containers.h (STLport 4.x) for a 28-byte record (STLport has no type traits for it, so every
// helper takes the `__false_type` path): `_Tp __x_copy = __x;` (a `rep movsd` of 7 dwords into the frame), the
// elems_after / n comparison, `__copy_backward_ptrs` inlined to the counted `__copy_backward(..., (int*)0)`, the
// public 3-argument `uninitialized_fill_n` in the second arm. Both arms start with the tag push, which VC7.1
// hoists above the `jbe`; the two final fill calls are tail-merged; old_finish reuses the dead `x` slot and every
// empty tag lives in the high byte of the `position` slot (`lea [ebp+0Bh]`, which needs the same-TU helper
// bodies below). Size TU: cl chooses the ebp frame itself.
// Leaf: ?_M_fill_insert@?$vector@VCDateAndTime@@V?$allocator@VCDateAndTime@@@std@@@std@@QAEXPAVCDateAndTime@@IABV3@@Z
// Naming wave 28 (family d3): the grow-insert 0x004125A0 is the protected STLport member (IAE; DECISIONS_W27 D3, the
//   own row's spelling ?_M_insert_overflow@?$vector@VCDateAndTime@@V?$allocator@VCDateAndTime@@@std@@@std@@IAEXPAVCDateAndTime@@ABV3@ABU__false_type@2@I_N@Z).
//   Was public (QAE).
#include <new>   // before the pragmas: the copy of placement new 0x00405C10 is a speed-mode body
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#include "engine/CDateAndTime.h"
// STLport's bodies of the four helpers as inline specialisations, each compiled as its home is: the two uninitialized ones for speed, fill and __copy_backward
// for size. As templates they would follow this file's own setting.
namespace std {
template<> inline CDateAndTime* __fastcall __uninitialized_copy(CDateAndTime* first, CDateAndTime* last, CDateAndTime* result, const __false_type&)     // 0x0040DED0
{ for (; first != last; ++first, ++result) _Construct(&*result, *first); return result; }
template<> inline CDateAndTime* __fastcall __uninitialized_fill_n(CDateAndTime* first, unsigned int n, const CDateAndTime& x, const __false_type&)   // 0x0040DF00
{ for (; n > 0; --n, ++first) _Construct(&*first, x); return first; }
}
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
namespace std {
template<> inline CDateAndTime* __fastcall __copy_backward(CDateAndTime* first, CDateAndTime* last, CDateAndTime* result, const random_access_iterator_tag&, int*)   // 0x00485372
{ for (int n = last - first; n > 0; --n) *--result = *--last; return result; }
template<> inline void __fastcall fill(CDateAndTime* first, CDateAndTime* last, const CDateAndTime& x)                                                // 0x0048521A
{ for (; first != last; ++first) *first = x; }
}
template void std::vector<CDateAndTime>::_M_fill_insert(CDateAndTime*, unsigned int, const CDateAndTime&);
