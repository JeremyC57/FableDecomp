// std::vector<C2DCoordI>::_M_fill_insert(pointer position, unsigned int n, const C2DCoordI& x) -- STLport insert of n copies of x before position (in place when capacity allows, else the growth path)
// Leaf: ?_M_fill_insert@?$vector@VC2DCoordI@@V?$allocator@VC2DCoordI@@@std@@@std@@QAEXPAVC2DCoordI@@IABV3@@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00656A40, 219 bytes, thiscall `ret 0Ch`. Callers: vector<C2DCoordI>::resize(n, x)
// @ 0x00656FAB (jmp 0x00656EED / call 0x00656FDF), which the landed CDrawQuickAccessIcons constructor 0x00652F0A calls on
// its EffectPositions member, so the element is C2DCoordI (Ego_r.pdb: long X, Y).
// Callees: __uninitialized_copy @ 0x00612830, __copy_backward(.., const random_access_iterator_tag&, int*) @ 0x00654EF4,
// fill @ 0x00654E67, __uninitialized_fill_n @ 0x00612860 (all `__fastcall`, shared with other 8-byte element types by
// identical-COMDAT folding), _M_insert_overflow @ 0x00618550 (growth path, atEnd defaulted false).
// Label correction: the catalog "std_vector_insert_CObjectFamilyEntry_range" is propagated; this is STLport 4.x
// `vector<C2DCoordI>::_M_fill_insert`.
// Shape: explicit instantiation of the shared STLport body. The POD x_copy is two dword copies into the frame ([ebp-8], [ebp-4]), and VC7.1 tail-merges the two
// `fill(.., &x_copy)` calls into one block.
// Opt: size-optimised TU with a frame pointer, /Gr. The four helpers this object also emits are the copies it had before, byte for byte.
#include <new>   // before the pragmas: the copy of placement new 0x00405C10 is a speed-mode body
#pragma optimize("y", off)
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#include "stlport/fable_containers.h"
#include "engine/C2DCoordI.h"
// Fidelity: scaffolding, not retail. STLport's bodies of the four helpers, each compiled as its home is: fill and __copy_backward for
//   size without a frame pointer, the two uninitialized ones for speed. As templates they would follow this file's own setting.
#pragma optimize("", on)
#pragma optimize("s", on)
namespace std {
template<> inline void __fastcall fill(C2DCoordI* first, C2DCoordI* last, const C2DCoordI& x)                         // 0x00654E67
{ for (; first != last; ++first) *first = x; }
template<> inline C2DCoordI* __fastcall __copy_backward(C2DCoordI* first, C2DCoordI* last, C2DCoordI* result,
    const random_access_iterator_tag&, int*)                                                                        // 0x00654EF4
{ for (int n = last - first; n > 0; --n) *--result = *--last; return result; }
}
#pragma optimize("", on)
namespace std {
template<> inline C2DCoordI* __fastcall __uninitialized_copy(C2DCoordI* first, C2DCoordI* last, C2DCoordI* result, const __false_type&)   // 0x00612830
{ for (; first != last; ++first, ++result) _Construct(&*result, *first); return result; }
template<> inline C2DCoordI* __fastcall __uninitialized_fill_n(C2DCoordI* first, unsigned int n, const C2DCoordI& x, const __false_type&) // 0x00612860
{ for (; n > 0; --n, ++first) _Construct(&*first, x); return first; }
}
#pragma optimize("y", off)
#pragma optimize("s", on)
template void std::vector<C2DCoordI>::_M_fill_insert(C2DCoordI*, unsigned int, const C2DCoordI&);
