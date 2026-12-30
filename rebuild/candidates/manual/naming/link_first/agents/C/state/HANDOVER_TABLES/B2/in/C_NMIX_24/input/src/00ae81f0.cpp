// std::vector<C3DGroup2>::_M_insert_overflow(C3DGroup2* pos, const C3DGroup2& x, const __false_type&, unsigned int fill_len, bool atend) -- STLport vector growth for the 16-byte skinning groups (CArray<C3DGroup2>): move into a size + max(size, fill_len) block with x inserted fill_len times at pos
// Leaf: ?_M_insert_overflow@?$vector@VC3DGroup2@@V?$allocator@VC3DGroup2@@@std@@@std@@IAEXPAVC3DGroup2@@ABV3@ABU__false_type@2@I_N@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AE81F0, 195 bytes, __fastcall `ret 14h`.
// Callers: _M_fill_insert 0x00AE82C0 (`_M_insert_overflow(pos, x, __false_type(), n)` when the spare capacity is short; that
//   is how resize 0x00AE8540 grows). push_back 0x00AE83D0 inlines its own copy of this body.
// Callees: malloc 0x00BFEA0E (allocator::allocate), __uninitialized_copy 0x00AE7480 (landed, x2), __uninitialized_fill_n
//   0x00AE74C0 (landed), vector<C3DVertexBlend2> copy ctor 0x00AE5D80 (the fill_len == 1 copy construct), _M_clear
//   0x00AE7FA0 (destroy the old groups, free the block).
// Layout: retail CArray<T> is an STLport vector {_M_start, _M_finish, _M_end_of_storage}; C3DGroup2 is {long BoneIndex,
//   CArray<C3DVertexBlend2> VertexBlends} = 16 bytes with the implicit copy constructor.
// Label: catalog "Vector_Insert_Pair128BitMultiple" is descriptive.
// Shape: STLport 4.6 _vector.c verbatim -- the shape of the landed vector<string>::_M_insert_overflow 0x00569E30 and of
//   the PSC-entry instantiation 0x00AF37F0: (max) through references, allocate, copy the prefix, _Copy_Construct when
//   fill_len == 1 else fill_n, copy the suffix unless atend, _M_clear(), _M_set(). The tag-taking callees carry same-TU
//   noinline bodies that never touch the tag, so every `__false_type()` temporary is homed on the atend slot.
// Pick-any: ??0?$CArray@VC3DVertexBlend2@@@@QAE@ABV0@@Z -- unreferenced (only its own .debug$F), comdat_cmp IDENTICAL to the landed emitter 0x00AE7480's copy; the implicit copy constructor of the shared CArray.h, expanded in place.
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY           // 0x00AE5D80
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY                    // 0x00AE7480
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N                  // 0x00AE74C0
#define FABLE_RETAIL_C3DGROUP2
#include "stlport/fable_containers.h"
#include "engine/C3DGroup2.h"
template void std::vector<C3DGroup2>::_M_insert_overflow(C3DGroup2*, const C3DGroup2&, const std::__false_type&, unsigned int, bool);
