// std::vector::reserve(size_type n) -- STLport vector<pair<C2DVector, unsigned char> >: grow the route-point storage to at least n elements, copying the old points into a fresh block and freeing the old one
// Leaf: ?reserve@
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
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_RESERVE
#define FABLE_RETAIL_STLP_VECTOR_RESERVE_ALLOCATE_AND_COPY
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_RESERVE_CONST_SOURCE_PASS33
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_DECL
#define FABLE_RETAIL_C2DVECTOR
#include "rebuild_abi.h"
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#include "engine/C2DVector.h"
template void std::vector<std::pair<C2DVector, unsigned char> >::reserve(unsigned int);
