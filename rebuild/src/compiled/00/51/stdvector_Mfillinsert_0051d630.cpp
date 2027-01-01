// std::vector::_M_fill_insert(CNavigationAreaUpdate::CNavigationLayerUpdate* __position, unsigned int __n, const CNavigationAreaUpdate::CNavigationLayerUpdate& __x) -- (vector<CNavigationAreaUpdate::CNavigationLayerUpdate>) STLport fill-insert of n copies of a navigation-layer update: shift in place when the capacity suffices (x copied first), else grow through _M_insert_overflow
// Leaf: ?_M_fill_insert@?$vector@VCNavigationLayerUpdate@CNavigationAreaUpdate@@V?$allocator@VCNavigationLayerUpdate@CNavigationAreaUpdate@@@std@@@std@@QAEXPAVCNavigationLayerUpdate@CNavigationAreaUpdate@@IABV34@@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x0051D630, 356 bytes, thiscall, `ret 0Ch`.
// Identity (proven): the landed resize(n, x) 0x0051D800 of vector<CNavigationAreaUpdate::CNavigationLayerUpdate> calls this
//   row as insert(end(), n, x) (its reloc binding is the spelling used here, protected); every helper it calls is a
//   landed or bound helper of that element: fill 0x0051CAA0, __uninitialized_fill_n 0x0051BBA0, the two member vector
//   copy constructors 0x00514EB0 (vector<C2DLineF>) / 0x0051B4C0 (vector<CSwitchableBlockage>), __destroy_aux
//   0x00519EF0 (CSwitchableBlockage). Element (Ego_r.pdb, STLport sizes): {vector<C2DLineF> LineList +0;
//   vector<CSwitchableBlockage> SwitchableBlockages +0xC} = 0x18 bytes (`imul 2AAAAAABh ; sar 2` = /0x18).
// Callees: vector<C2DLineF>(const vector&) 0x00514EB0, vector<CSwitchableBlockage>(const vector&) 0x0051B4C0,
//   __uninitialized_copy 0x0051C590 (twice), __copy_backward 0x0051C710 (__copy_backward_ptrs inline), fill 0x0051CAA0
//   (twice), __uninitialized_fill_n 0x0051BBA0 (the uninitialized_fill_n front end inline), __destroy_aux 0x00519EF0
//   (~x_copy), free 0x00BFEA14 (x_copy's two buffers), _M_insert_overflow 0x0051D400. The free helpers are __fastcall.
// Shape: STLport 4.6 vector.c `_M_fill_insert` verbatim (landed model 0x00A4A3D0); x_copy is the 0x18-byte frame and its
//   implicit destructor runs inline (C2DLineF is trivially destructible, so LineList only frees); the tags sit in the
//   dead __n slot.
// Model: stlport/fable_containers.h and engine/CNavigationAreaUpdate.h with the switches of its helpers' rows (0x0051D400, 0x0051BBA0, 0x0051C590) without their two
//   noinline ones, which change nothing here, /Gr.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_ORIGINAL_COPY_DISPATCH_PASS22
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_C2DLINEF_NAVIGATION_COPY_PASS33
#define FABLE_RETAIL_STLP_LIST_ASSIGN_POPBACK_DECL
#define FABLE_RETAIL_C2DVECTOR
#include "rebuild_abi.h"
#include "engine/CNavigationAreaUpdate.h"
typedef CNavigationAreaUpdate::CNavigationLayerUpdate Layer;
template void std::vector<Layer>::_M_fill_insert(Layer*, unsigned int, const Layer&);
