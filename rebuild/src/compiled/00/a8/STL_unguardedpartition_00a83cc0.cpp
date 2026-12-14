// std::__unguarded_partition(SKeyedList* first, SKeyedList* last, SKeyedList pivot, CKeyPairCompareLess comp) -- SGI quicksort partition step over (unsigned __int64 key, list) pairs: advance from both ends past elements on the correct side of the pivot key and swap the strays; returns the split point
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A83CC0, 88 bytes (+ int3 padding), `ret 14h`: /Gr `__fastcall` (first in
//   ecx -> esi, last in edx -> edi; the 16-byte pivot by value and the empty comparator on the stack).
// Identity: the only caller is 0x00A85137 (the introsort loop 0x00A85050) of the CNavQuadTree TU's
//   CVectorMap<unsigned __int64, list<C2DLineF> > sort (the 16-byte pair of the landed sort_heap 0x00A84470). The catalog
//   label "Partition_GuiTree_16ByteElements" is descriptive.
// Callees: iter_swap 0x00A82B10 (`__fastcall`, the two element pointers in ecx/edx), list::~list 0x005127A0 (the
//   by-value pivot destroyed by the callee).
// Shape: SGI `for (;;) { while (comp(*first, pivot)) ++first; --last; while (comp(pivot, *last)) --last; if (!(first <
//   last)) return first; iter_swap(first, last); ++first; }` -- the pivot key held in ebp (low) / ebx (high), the
//   unsigned 64-bit key comparisons inline, the second scan folded into one decrement loop; the pivot's list destroyed on
//   the way out.
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   Same-TU stand-in for list::~list 0x005127A0 (the STLport clear + sentinel free): with only a declaration VC7.1 treats
//   the by-value pivot as address-exposed for the whole function and re-reads its key after every iter_swap call; with a
//   body it can see that `this` does not escape, so the key stays in ebx/ebp as retail.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00a83cc0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??$__unguarded_partition@PAU?$pair@_KV?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@@std@@U12@V?$CKeyPairCompareLess@_KV?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@@@@std@@YIPAU?$pair@_KV?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@@0@PAU10@0U10@V?$CKeyPairCompareLess@_KV?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@@@@Z
// Flags: /O2 /Oy /W3 /Gr
#define FABLE_RETAIL_STLP_LIST_ASSIGN_BODY
#define FABLE_RETAIL_STLP_SORT_INTERNALS
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/C2DLineF.h"
#include "engine/CVectorMap.h"

typedef std::pair<unsigned __int64,std::list<C2DLineF> > LineEntry;
typedef CKeyPairCompareLess<unsigned __int64,std::list<C2DLineF> > LineLess;
namespace std {
template LineEntry* FABLE_FASTCALL __unguarded_partition(LineEntry*, LineEntry*, LineEntry, LineLess);
}
