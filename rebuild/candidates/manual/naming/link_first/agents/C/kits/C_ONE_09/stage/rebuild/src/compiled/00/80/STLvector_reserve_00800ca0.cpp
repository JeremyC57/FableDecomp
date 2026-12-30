// public: void __thiscall std::vector<std::pair<C2DVector, unsigned char>, std::allocator<std::pair<C2DVector, unsigned char>>>::reserve(unsigned int)
// Leaf: ?reserve@?$vector@U?$pair@VC2DVector@@E@std@@V?$allocator@U?$pair@VC2DVector@@E@std@@@2@@std@@QAEXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00800CA0, 141 bytes (+ int3 padding to 144), __fastcall, `ret 4`.
//   Caller: CNavigatorAStar::CalculateRouteFromTo 0x00A1D5D0 (`route.reserve(Route.size())`, landed).
// Name: STLport 4.x `vector::reserve`; the catalog's "std_vector_Reserve" is the leaf.
// Callees: vector::_M_allocate_and_copy(n, first, last) 0x00800380 (this chunk), MSVCR71 malloc 0x00BFEA0E / free
//   0x00BFEA14 (the retail STLport allocator).
// Layout: 12-byte STLport vector (_M_start, _M_finish, _M_end_of_storage) of 9-byte pack(1) pair<C2DVector, unsigned char>.
// Shape: STLport 4.x `if (capacity() < n) { old = size(); if (_M_start) { tmp = _M_allocate_and_copy(n, _M_start,
//   _M_finish); _M_clear(); } else tmp = allocate(n); _M_set(tmp, tmp + old, tmp + n); }` -- capacity() and size()
//   are the signed pointer differences (reciprocal multiply by 9) compared unsigned; _M_clear's destroy is trivial and
//   its deallocate is `if (p) free(p)`.
// Name: as in the PDB name sets; the class is the one of the shared header.
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE
#define FABLE_RETAIL_CTCTALK_ANIM_RESERVE_CONST_PASS31
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22
#define FABLE_RETAIL_STLP_VECTOR_RESERVE
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_RESERVE_ALLOCATE_AND_COPY
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_NOINLINE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CANIMINIT_STRAFE_CALLED_PASS24
#define FABLE_RETAIL_C2DVECTOR
#include "engine/C2DVector.h"
#include "stlport/fable_containers.h"
template void std::vector<std::pair<C2DVector, unsigned char>, std::allocator<std::pair<C2DVector, unsigned char> > >::reserve(unsigned int);
