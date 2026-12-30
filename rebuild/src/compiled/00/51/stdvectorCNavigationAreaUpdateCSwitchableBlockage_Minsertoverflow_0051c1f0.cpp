// std::vector<CNavigationAreaUpdate::CSwitchableBlockage>::_M_insert_overflow(value_type* position, const value_type& x, const __false_type&, unsigned int fill_len, bool atend) -- STLport non-POD vector growth for a navigation layer update's switchable blockages (UniqueID, line list): allocate old + max(old, n), copy the head, construct the n new copies, copy the tail, destroy and free the old block
// Leaf: ?_M_insert_overflow@?$vector@VCSwitchableBlockage@CNavigationAreaUpdate@@V?$allocator@VCSwitchableBlockage@CNavigationAreaUpdate@@@std@@@std@@IAEXPAVCSwitchableBlockage@CNavigationAreaUpdate@@ABV34@ABU__false_type@2@I_N@Z
//
// Retail 0x0051C1F0, 208 bytes, thiscall `ret 14h`.  Callees: 0x00BFEA0E malloc, 0x0051A810 __uninitialized_copy (twice),
//   0x005199E0 CSwitchableBlockage copy constructor (the fill_len == 1 _Construct), 0x0051A880 __uninitialized_fill_n,
//   0x00519EF0 __destroy_aux (landed), 0x00BFEA14 free.
// Caller: the vector's push_back 0x0051C850 (landed).
// Element: Ego_r.pdb CNavigationAreaUpdate::CSwitchableBlockage {unsigned __int64 UniqueID +0; list<C2DLineF> LineList +8}
//   (16 bytes with the PC STLport 4-byte list), the element of CNavigationLayerUpdate::SwitchableBlockages (+0xC). Earlier
//   landed as vector<pair<unsigned __int64, list<C2DLineF> > >, the CNavQuadTree TU's same-layout vector -- but that
//   instance is the byte twin 0x00A84C20 (with its own twins 0x00A825D0 copy, 0x00A83420 __destroy_aux, 0x00A830A0
//   fill, 0x00A84FB0 push_back), while this TU's callers are the area-update code: the same __destroy_aux 0x00519EF0
//   serves the landed __destroy_aux<CNavigationLayerUpdate> 0x0051CD80 and vector<CSwitchableBlockage>::operator=
//   0x0051BCD0, and 0x00509A20 pushes onto layer +0xC through the same copy 0x005199E0 / __uninitialized_copy 0x0051A810.
//   No ICF in retail: two bodies, two instances.
// Shape: the 0x0051C110 template -- STLport `_M_insert_overflow(..., const __false_type&, ...)` with const-reference max,
//   `len ? malloc(len * 16) : 0`, head copy, `fill_len == 1` _Construct (null test, then the out-of-line pair copy) or
//   __uninitialized_fill_n, tail copy unless atend, _M_clear (__destroy_aux + `if (_M_start) free`) and _M_set.
// Lever: as 0x0051C110 -- the `__false_type()` temporaries overlay the live atend slot only when the receiving
//   templates are same-TU __declspec(noinline) bodies with the tag unnamed; the element copy constructor is declared only.
// Label: catalog "Vector_InsertRangeGeneric_CMusicSetEntry" (propagated).
#define FABLE_RETAIL_STLP_LIST
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_DESTROY_RANGE_NOINLINE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_PASS22_FLARE_ABI
#define FABLE_RETAIL_STLP_LIST_COPY_CTOR
#define FABLE_RETAIL_STLP_LIST_INSERT_DISPATCH_DECL_PASS33
#include "engine/CNavigationAreaUpdate.h"
typedef CNavigationAreaUpdate::CSwitchableBlockage CSwitchableBlockage;
template void std::vector<CSwitchableBlockage>::_M_insert_overflow(CSwitchableBlockage*, const CSwitchableBlockage&, const std::__false_type&, unsigned int, bool);
