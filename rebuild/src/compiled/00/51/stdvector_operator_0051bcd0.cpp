// std::vector::operator=(const vector& x) -- STLport assignment of a vector<CNavigationAreaUpdate::CSwitchableBlockage>: reallocate and copy-construct when x is larger than the capacity, else assign over the live elements and destroy the surplus, or assign the overlap and copy-construct the rest
// Retail: Fable.exe (TLC, VC7.1) @ 0x0051BCD0, 285 bytes (0x11B + int3 padding), thiscall `ret 4`, returns this.
// Identity: the 16-byte element is Ego_r.pdb CNavigationAreaUpdate::CSwitchableBlockage {unsigned __int64 UniqueID;
//   list<C2DLineF> LineList} (+0xC padding; landed default ctor 0x005155F0); its four callers are the
//   CNavigationLayerUpdate algorithms (0x0051C6F5 in the record __copy, 0x0051C747 copy_backward, 0x0051CABF fill,
//   0x0051CB11 __copy) assigning the record's SwitchableBlockages vector. The catalog label "Vector_ReAllocate" is
//   descriptive.
// Callees: malloc 0x00BFEA0E / free 0x00BFEA14 (inline allocate / deallocate), __uninitialized_copy<const
//   CSwitchableBlockage*, CSwitchableBlockage*> 0x0051AC00, __destroy_aux 0x00519EF0, __copy(..., const
//   random_access_iterator_tag&, int*) 0x00519FF0 (all __fastcall; same-TU noinline stand-ins here).
// Shape: STLport 4.6 operator= verbatim (`_M_allocate_and_copy` + `_M_clear` in the growth arm, `__copy_ptrs` +
//   `_Destroy` / `__uninitialized_copy` in the others): with same-TU noinline bodies for the three out-of-line
//   helpers every tag temporary shares the dead x argument slot (which also homes x._M_finish) and __copy's null
//   distance pointer is pushed once above the size() >= xlen test, as retail.
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/00509a20/respell/0051bcd0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Flags: /Gr
// Leaf: ??4?$vector@VCSwitchableBlockage@CNavigationAreaUpdate@@V?$allocator@VCSwitchableBlockage@CNavigationAreaUpdate@@@std@@@std@@QAEAAV01@ABV01@@Z
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_ORIGINAL_COPY_DISPATCH_PASS22
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#define FABLE_RETAIL_C2DLINEF_NAVIGATION_COPY_PASS33
#define FABLE_RETAIL_STLP_LIST_ASSIGN_POPBACK_DECL
#define FABLE_RETAIL_C2DVECTOR
#include "rebuild_abi.h"
#include "engine/CNavigationAreaUpdate.h"
typedef CNavigationAreaUpdate::CNavigationLayerUpdate Layer;
typedef CNavigationAreaUpdate::CSwitchableBlockage Block;
namespace std {template vector<Block>& vector<Block>::operator=(const vector<Block>&);}
