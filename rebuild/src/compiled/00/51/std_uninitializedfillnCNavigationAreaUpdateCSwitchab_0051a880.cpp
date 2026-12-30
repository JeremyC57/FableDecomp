// std::__uninitialized_fill_n<CNavigationAreaUpdate::CSwitchableBlockage*, unsigned int, CNavigationAreaUpdate::CSwitchableBlockage>(first, n, const CSwitchableBlockage& x, const __false_type&) -- copy-construct n switchable blockages (UniqueID, line list) into raw storage at first and return first + n
// Leaf: ??$__uninitialized_fill_n@PAVCSwitchableBlockage@CNavigationAreaUpdate@@IV12@@std@@YIPAVCSwitchableBlockage@CNavigationAreaUpdate@@PAV12@IABV12@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0051A880, 109 bytes, __fastcall (first ecx, n edx; x and the empty tag on the stack, `ret 8`).
// Callers: one, 0x0051C26A -- the vector's _M_insert_overflow 0x0051C1F0 (landed; it names this callee and the element).
// Callees: malloc 0x00BFEA0E (the list's 0x18-byte header node), list<C2DLineF>::_M_insert_dispatch(iterator,
//   const_iterator, const_iterator, const __false_type&) 0x005152C0.
// Element: Ego_r.pdb CNavigationAreaUpdate::CSwitchableBlockage {unsigned __int64 UniqueID +0; list<C2DLineF> LineList +8}
//   (16 bytes, +0xC padding). Earlier landed as the CNavQuadTree pair<unsigned __int64, list<C2DLineF> >, whose instance
//   is this body's byte twin 0x00A830A0 in the CNavQuadTree TU; this one is in the area-update TU with the blockage vector's
//   code (its one caller is vector<CSwitchableBlockage>::_M_insert_overflow 0x0051C1F0). No ICF in retail: two bodies, two instances.
//   Retail STLport list = one header-node pointer, node 0x18 bytes: next, prev, the 16-byte C2DLineF.
// Label: catalog "vector<unsigned __int64>::_Ufill" is propagated across the byte-identical-shaped STLport helpers.
// Shape: STLport 4.6 __uninitialized_fill_n verbatim (unsigned n so `jbe`, the count spilled to the `push ecx` frame word)
//   with the blockage's implicit memberwise copy inline: the key as two dwords, then list's copy constructor -- `_List_base(a)` nulls
//   the node word before the malloc and self-links the header, then `insert(begin(), x.begin(), x.end())` forwards to the
//   out-of-line _M_insert_dispatch: the iterator has a user copy constructor so `pos` is built in its argument slot, the
//   const_iterators are pushed as plain words and the empty __false_type temporary is homed in the dead `x` slot (as the
//   landed __uninitialized_copy 0x00A82730 of the same list).
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_PASS22_FLARE_ABI
#define FABLE_RETAIL_STLP_LIST_COPY_CTOR
#define FABLE_RETAIL_STLP_LIST_INSERT_DISPATCH_DECL_PASS33
#include "engine/CNavigationAreaUpdate.h"
typedef CNavigationAreaUpdate::CSwitchableBlockage CSwitchableBlockage;
typedef CNavigationAreaUpdate::CNavigationLayerUpdate CNavigationLayerUpdate;
template CSwitchableBlockage* __fastcall std::__uninitialized_fill_n(CSwitchableBlockage*, unsigned int, const CSwitchableBlockage&, const std::__false_type&);
