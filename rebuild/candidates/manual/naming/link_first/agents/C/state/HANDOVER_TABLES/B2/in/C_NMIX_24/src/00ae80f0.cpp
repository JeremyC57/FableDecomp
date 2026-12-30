// std::vector<C3DGroup2>::reserve(unsigned int n) -- grow the skinning-group array (CArray<C3DGroup2>) to capacity n: allocate, copy the groups across and release the old block, or just allocate when the array never had storage
// Leaf: ?reserve@?$vector@VC3DGroup2@@V?$allocator@VC3DGroup2@@@std@@@std@@QAEXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AE80F0, 163 bytes, __fastcall `ret 4`.
// Callers: CVectorPairOwner::ReserveBoth 0x00AE3330 (landed; the program's SimGroups / NonSimGroups) and the program loader
//   0x00AE3948.
// Callees: malloc 0x00BFEA0E (allocator::allocate), __uninitialized_copy<C3DGroup2*> 0x00AE7480 (landed; the non-const instance -- reserve copies from _M_start, a _Tp*; the const instance is 0x00AE7530), _M_clear 0x00AE7FA0.
// Layout: retail CArray<T> is an STLport vector {_M_start, _M_finish, _M_end_of_storage}; C3DGroup2 is {long BoneIndex,
//   CArray<C3DVertexBlend2> VertexBlends} = 16 bytes.
// Label: catalog "Container_Reserve" is descriptive.
// Shape: STLport 4.6 _vector.c verbatim (`if (capacity() < n) { old_size = size(); if (_M_start) { tmp =
//   _M_allocate_and_copy(n, _M_start, _M_finish); _M_clear(); } else tmp = allocate(n); _M_set(tmp, tmp + old_size,
//   tmp + n); }`); _M_allocate_and_copy inline, __uninitialized_copy 0x00AE7480 a call that never
//   touches its tag, so the `__false_type()` temporary and the spilled tmp share the dead n argument slot. All of it is the shared container's template, instantiated.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_RESERVE
#define FABLE_RETAIL_STLP_VECTOR_RESERVE_ALLOCATE_AND_COPY
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY             // 0x00AE5D80
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY                    // 0x00AE7480
#define FABLE_RETAIL_C3DGROUP2
#include "stlport/fable_containers.h"
#include "engine/C3DGroup2.h"
template void std::vector<C3DGroup2>::reserve(unsigned int);
