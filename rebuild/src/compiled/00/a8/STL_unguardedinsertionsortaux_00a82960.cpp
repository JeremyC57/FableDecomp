// std::__unguarded_insertion_sort_aux(SSwitchableLineList* first, SSwitchableLineList* last, SSwitchableLineList*, CSwitchableLineListLess comp) -- unguarded insertion sort of the 16-byte (unsigned __int64 ID, list of lines) switchable line-list entries: each entry, copied by value (key + a fresh copy of its list), goes through the unguarded insert
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A82960, 109 bytes, `ret 8` (/Gr: first in ecx, last in edx; the null value-type
//   pointer and the empty comparator's slot on the stack).
// Callees: malloc 0x00BFEA0E (the copy's list sentinel), list<C2DLineF>::_M_insert_dispatch 0x005152C0 (landed),
//   __unguarded_linear_insert 0x00A81E20 (this chunk; it destroys the by-value copy).
// Identity: element = pair<unsigned __int64, list<C2DLineF> > (CNavigationLayer::SwitchableLineLists). Callers: the
//   __final_insertion_sort 0x00A83417 and two more sort drivers. Catalog `_Copy_impl<CNavigationPosition*,...>` is
//   propagated (wrong element and helper).
// Shape: STLport 4.6 verbatim -- `for (i = first; i != last; ++i) __unguarded_linear_insert(i, _Tp(*i), comp);` with
//   the pair's copy ctor inline into the argument area (key words, `_List_base(a)` with the zeroed proxy and the
//   self-linked sentinel, then the out-of-line range insert: `pos` built in its slot through the iterator's user copy
//   ctor, the __false_type temporary homed in the comparator's argument slot -- which needs the range insert's body
//   in the TU: a same-TU noinline stand-in that never touches the tag; declaration-only it gets its own frame slot,
//   110 v 109); the comparator's operator() stays declaration-only (never called here).
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   0x005152C0 (landed): the real range insert as a same-TU noinline body; it never touches the tag.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00a82960 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??$__unguarded_insertion_sort_aux@PAU?$pair@_KV?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@@std@@U12@V?$CKeyPairCompareLess@_KV?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@@@@std@@YIXPAU?$pair@_KV?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@@0@00V?$CKeyPairCompareLess@_KV?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@@@@Z
// Flags: /O2 /Oy /W3 /Gr
#define FABLE_RETAIL_STLP_UNGUARDED_INSERTION_SORT_AUX_BODY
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
template void FABLE_FASTCALL __unguarded_insertion_sort_aux(LineEntry*, LineEntry*, LineEntry*, LineLess);
}
