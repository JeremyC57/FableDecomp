// std::vector<CGraphicInfo>::_M_fill_insert(CGraphicInfo* pos, unsigned int n, const CGraphicInfo& x) -- STLport insert of n copies of a graphic info record: inside the spare capacity shift the tail (copy-construct / assign backwards) and fill with a local copy of x, else grow through _M_insert_overflow
// Leaf: ?_M_fill_insert@?$vector@VCGraphicInfo@@V?$allocator@VCGraphicInfo@@@std@@@std@@QAEXPAVCGraphicInfo@@IABV3@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A01290, 294 bytes, thiscall `ret 0Ch` (pos, n, &x). Callers: the inline
//   insert(pos, n, x) wrapper 0x00A01640 (jmp) and 0x00A017E8 (vector<CGraphicInfo>::resize). The catalog label
//   "Vector_InsertElements" is descriptive.
// Callees: __uninitialized_copy(first, last, result, const __false_type&) @ 0x009FFEB0 (`__fastcall`, `ret 8`),
//   __copy_backward_ptrs(first, last, result, const __false_type&) @ 0x00A00460 (`ret 8`, __copy_backward inlined),
//   fill(first, last, val) @ 0x009FFF90 (landed, `ret 4`), uninitialized_fill_n(first, n, x) @ 0x009FFFC0 (landed,
//   `ret 4`, the __false_type __uninitialized_fill_n inlined), _M_insert_overflow(pos, x, const __false_type&, n, false)
//   @ 0x00A01120.
// Layout: Ego_r.pdb CGraphicInfo (0x2C bytes): Header +0x00, TextureType +0x1C, Bank +0x20, Index +0x24, Frames +0x28;
//   implicit copy (`rep movsd` of 11 dwords into the local x_copy); the destructor's clears of the dead local vanish.
// Shape: STLport 4.6 `_M_fill_insert(pos, n, x)` verbatim over the __false_type helpers (the CGraphicInfoFrame
//   sibling 0x00A00F50); for this element VC7.1 kept __copy_backward_ptrs and uninitialized_fill_n out of line. The
//   helpers are the plain STLport bodies, which never touch their tag, so VC7.1 homes the tag
//   temporaries on the live `pos` argument slot.
// Flags: /Gr
#include "rebuild_abi.h"
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_CGRAPHICDATABANK_SURFACECOMPOSITION
#include "stlport/fable_containers.h"
#include "engine/CGraphicInfo.h"

template void std::vector<CGraphicInfo>::_M_fill_insert(CGraphicInfo*, unsigned int, const CGraphicInfo&);
