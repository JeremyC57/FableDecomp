// std::vector<CCardDef,std::allocator<CCardDef> >::_M_insert_overflow(CCardDef* position, const CCardDef& x, const __false_type&, unsigned int fillLength, bool atEnd) -- STLport growth path for the card defs: allocate size + max(size, n) slots, copy-construct the prefix, the n copies of x and (unless at the end) the suffix, then release the old block
// Leaf: ?_M_insert_overflow@?$vector@VCCardDef@@V?$allocator@VCCardDef@@@std@@@std@@IAEXPAVCCardDef@@ABV3@ABU__false_type@2@I_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004FA434, 226 bytes, `ret 14h` (thiscall: position, x, the tag, fillLength, atEnd).
// Identity: single caller 0x004FA3D8, the overflow branch of vector<CCardDef>::_M_fill_insert. Stride 0x44 = CCardDef
//   (vtable 0x01243A44; its copy constructor runs CParentDefClassBase(const CParentDefClassBase&) @ 0x0046EE98 then
//   the CardName / CardVal dword copies). Catalog label "ShoveHaPennyRegionDef_OnReadFinished" is propagated.
//   test plus the inlined copy constructor; manifest "_Cons_val" is propagated); vector::_M_clear @ 0x004EC01C (manifest
//   "CActiveFile::OnReadFinished" is propagated: __destroy_aux of [start, finish) then free).
//   (CPrizeScoreDef) and the landed 0x00472D79, with `_Construct` out of line (a /Gr algorithm instance) and
//   __uninitialized_copy / __uninitialized_fill_n, allocate and max inline; size() is an `idiv` by 0x44.
//   retail is 0x39 (the CCardDef members start at +0x3C, sizeof 0x44), so a local base model stands in.
//   vtable 0x01230CBC, 0x39 bytes packed; ctor 0x00430370, ~CParentDefClassBase 0x00430300, copy 0x0046EE98,
//   operator= 0x00431ED0).
// Body: the shared STLport template, explicit instantiation (form of the landed row 0x004EDD13 of the same function)
#pragma optimize("y", off)
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_VECTOR_CLEAR_DECL
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_QUICK_MENU_PAIR_ALLOCATE_PASS27
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE
#define FABLE_RETAIL_STLP_UNINIT_FILL_N_FORCEINLINE
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL_DECL
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CCardDef.h"
template void std::vector<CCardDef, std::allocator<CCardDef> >::_M_insert_overflow(CCardDef *, CCardDef const&, std::__false_type const&, unsigned int, bool);
