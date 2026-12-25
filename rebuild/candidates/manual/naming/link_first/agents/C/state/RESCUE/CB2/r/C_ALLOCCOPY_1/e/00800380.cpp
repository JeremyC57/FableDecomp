// std::vector::_M_allocate_and_copy(size_type n, const_pointer first, const_pointer last) -- STLport vector<pair<C2DVector, unsigned char> >: allocate room for n route points and copy-construct [first, last) into it; returns the new block
// Leaf: ?_M_allocate_and_copy@
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00800380, 89 bytes (+ int3 padding), __fastcall (`this` unused), `ret 0Ch`.
//   Caller: vector<pair<C2DVector, unsigned char> >::reserve 0x00800CA0 (this chunk), the route vector of
//   CTCPreCalculatedNavigationRoute (Ego_r.pdb `Route`) and CNavigatorAStar::CalculateRouteFromTo 0x00A1D5D0.
// Name: STLport 4.x member (the donor's Dinkumware build has no counterpart); the catalog's
//   "std_vector_Allocate_9ByteElements" is descriptive.
// Callees: MSVCR71 malloc 0x00BFEA0E (the retail STLport allocator is malloc/free).
// Layout: 9-byte pair<C2DVector, unsigned char> (pack(1), the landed 0x008002F0 / 0x00A1D5D0 model; C2DVector has the
//   memberwise user copy constructor).
// Shape: `allocate(n)` inlined (`n != 0 ? malloc(n * 9) : 0`), then STLport's `__uninitialized_copy(first, last,
//   result, __false_type())` inlined: a placement-new (null-tested) memberwise copy per element; the untouched block
//   pointer is returned.
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22
#define FABLE_RETAIL_C2DVECTOR
#include "stlport/fable_containers.h"
#include "engine/C2DVector.h"
template std::pair<C2DVector, unsigned char>* std::vector<std::pair<C2DVector, unsigned char> >::_M_allocate_and_copy<const std::pair<C2DVector, unsigned char>*>(unsigned int, const std::pair<C2DVector, unsigned char>*, const std::pair<C2DVector, unsigned char>*);
