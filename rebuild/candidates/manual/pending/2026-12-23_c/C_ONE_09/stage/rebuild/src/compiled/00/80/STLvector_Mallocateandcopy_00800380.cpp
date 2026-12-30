// std::vector::_M_allocate_and_copy(size_type n, const_pointer first, const_pointer last) -- STLport vector<pair<C2DVector, unsigned char> >: allocate room for n route points and copy-construct [first, last) into it; returns the new block
// Leaf: ??$_M_allocate_and_copy@PBU?$pair@VC2DVector@@E@std@@@?$vector@U?$pair@VC2DVector@@E@std@@V?$allocator@U?$pair@VC2DVector@@E@std@@@2@@std@@IAEPAU?$pair@VC2DVector@@E@1@IPBU21@0@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00800380, 89 bytes (+ int3 padding), __fastcall (`this` unused), `ret 0Ch`.
//   Caller: vector<pair<C2DVector, unsigned char> >::reserve 0x00800CA0 (this chunk), the route vector of
//   CTCPreCalculatedNavigationRoute (Ego_r.pdb `Route`) and CNavigatorAStar::CalculateRouteFromTo 0x00A1D5D0.
// Name: STLport 4.6 _vector.h member template, instance for const pair* (the donor's Dinkumware build has no counterpart); the catalog's
//   "std_vector_Allocate_9ByteElements" is descriptive.
// Callees: MSVCR71 malloc 0x00BFEA0E (the retail STLport allocator is malloc/free).
// Layout: 9-byte pair<C2DVector, unsigned char> (pack(1), the landed 0x008002F0 / 0x00A1D5D0 model; C2DVector has the
//   memberwise user copy constructor).
// Shape: `allocate(n)` inlined (`n != 0 ? malloc(n * 9) : 0`), then STLport's `__uninitialized_copy(first, last,
//   result, __false_type())` inlined: a placement-new (null-tested) memberwise copy per element; the untouched block
//   pointer is returned.
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22
#define FABLE_RETAIL_STLP_VECTOR_RESERVE
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CANIMINIT_STRAFE_CALLED_PASS24
#define FABLE_RETAIL_C2DVECTOR
#include "engine/C2DVector.h"
#include "stlport/fable_containers.h"

typedef std::pair<C2DVector, unsigned char> CRoutePoint;   // 9 bytes
template CRoutePoint* std::vector<CRoutePoint, std::allocator<CRoutePoint> >::_M_allocate_and_copy<const CRoutePoint*>(unsigned int n, const CRoutePoint* first, const CRoutePoint* last);
