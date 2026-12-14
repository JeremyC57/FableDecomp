// std::__insertion_sort(SKeyedList* first, SKeyedList* last, CKeyPairCompareLess comp) -- SGI insertion sort over (unsigned __int64 key, list) pairs: each element from the second on is passed by value to __linear_insert against the sorted prefix
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A848C0, 117 bytes (+ int3 padding), `ret 4`: /Gr `__fastcall` (first in
//   ecx, spilled to the `push ecx` frame word; last in edx -> ebx; the empty comparator on the stack).
// Identity: callers 0x00A84D90/0x00A84DAE and 0x00A853ED/0x00A85407 are the two __final_insertion_sort arms (the
//   `last - first > 16` split) of the navigation quad-tree TU's CVectorMap<unsigned __int64, list<C2DLineF> > sort; the
//   callee 0x00A843F0 is __linear_insert. The catalog's "Vector_ForEach_ConstructList" is descriptive.
// Callees: malloc 0x00BFEA0E (the copied list's sentinel), list::_M_insert_dispatch 0x005152C0, __linear_insert
//   0x00A843F0 (`__fastcall`, `ret 14h`).
// Shape: SGI `if (first == last) return; for (i = first + 1; i != last; ++i) __linear_insert(first, i, value_type(*i),
//   comp);` -- the by-value pair copy built in its argument slot INLINE here (key dwords, then STLport's list copy
//   constructor: proxy zeroed, malloc(18h) sentinel self-linked, `insert(begin(), x.begin(), x.end())` with the position
//   iterator copy-constructed into its slot and the empty tag homed in the comparator's slot -- the same-TU noinline
//   _M_insert_dispatch stand-in, as in __pop_heap 0x00A83570).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00a848c0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??$__insertion_sort@PAU?$pair@_KV?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@@std@@V?$CKeyPairCompareLess@_KV?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@@@@std@@YIXPAU?$pair@_KV?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@@0@0V?$CKeyPairCompareLess@_KV?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@@@@Z
// Flags: /O2 /Oy /W3 /Gr
#define FABLE_RETAIL_STLP_INSERTION_SORT_BODY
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
template void FABLE_FASTCALL __insertion_sort(LineEntry*, LineEntry*, LineLess);
}
