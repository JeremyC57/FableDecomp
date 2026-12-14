// std::__uninitialized_fill_n(CLineList* first, unsigned int n, const CLineList& x, const __false_type&) -- copy-construct n lists of lines from x into raw storage (each gets its own sentinel, then a copy of every line), return the end
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A826D0, 83 bytes (+ int3 padding to 96), `ret 8` (/Gr: first in ecx, n in edx;
//   x and the tag reference on the stack).
// Callees: malloc 0x00BFEA0E (the 0x18-byte sentinel), list<C2DLineF>::_M_insert_dispatch 0x005152C0 (landed).
// Identity: element = list<C2DLineF> -- CNavigationLayer::LineLists (Ego_r.pdb vector<list<C2DLineF> >), 4 bytes in
//   retail STLport. Caller: the vector's fill insert / resize of this TU. Catalog `_Fill_n<unsigned_long*,...>` is
//   propagated (wrong element and helper).
// Shape: STLport 4.6 verbatim -- `for (; n > 0; --n, ++cur) _Construct(&*cur, x); return cur;` (unsigned n: `test ;
//   jbe`; placement-new null test) with list's copy ctor inline (`_List_base(a)`: proxy zeroed, sentinel malloc'd and
//   self-linked, then `insert(begin(), x.begin(), x.end())` out of line; the __false_type temporary homed in the dead
//   x argument slot, x itself kept in edi).
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/00a7a8d0/respell/00a826d0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??$__uninitialized_fill_n@PAV?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@IV12@@std@@YIPAV?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@0@PAV10@IABV10@ABU__false_type@0@@Z
// Flags: /O2 /Oy /W3 /Gr
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/C2DLineF.h"

typedef std::list<C2DLineF> Lines;
template Lines* FABLE_FASTCALL std::__uninitialized_fill_n(Lines*, unsigned int, const Lines&, const std::__false_type&);
