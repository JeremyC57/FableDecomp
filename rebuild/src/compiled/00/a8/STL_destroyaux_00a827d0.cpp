// std::__destroy_aux(CLineList* first, CLineList* last, const __false_type&) -- destroy a range of lists of lines: free every node of each list, re-link its sentinel to itself, then free the sentinel
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A827D0, 80 bytes, `ret 4` (/Gr: first in ecx, last in
//   edx; the tag reference on the stack, never read).
// Callees: free 0x00BFEA14 (the 0x18-byte nodes, then the sentinel).
// Identity: element = list<C2DLineF> -- CNavigationLayer::LineLists (Ego_r.pdb vector<list<C2DLineF> >); C2DLineF is
//   trivially destructible, so only the node frees remain. Catalog "DestroyBinaryTreeRange" is descriptive (wrong).
// Shape: STLport 4.6 verbatim -- `for (; first != last; ++first) _Destroy(&*first);` with the list destructor
//   (`~_List_base() { clear(); _M_node.deallocate(_M_node._M_data, 1); }`) and `_List_base::clear()` inline: the
//   sentinel is re-read from the list after every free and every link store; node frees carry no null test (the node
//   was just dereferenced), the sentinel's deallocate keeps it.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00a827d0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??$__destroy_aux@PAV?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@@std@@YIXPAV?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@0@0ABU__false_type@0@@Z
// Flags: /O2 /Oy /W3 /Gr
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/C2DLineF.h"
namespace std {
template void FABLE_FASTCALL __destroy_aux(list<C2DLineF>*, list<C2DLineF>*, const __false_type&);
}
