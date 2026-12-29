// Leaf: ??$__linear_insert@PAU?$pair@JV?$CDefPointer@$$CBVCContextSensitiveItemDef@@@@@std@@U12@VCContextSensitivePriorityCompare@@@std@@YIXPAU?$pair@JV?$CDefPointer@$$CBVCContextSensitiveItemDef@@@@@0@0U10@VCContextSensitivePriorityCompare@@@Z
// std::__linear_insert<CPriorityDefPair*, CPriorityDefPair, CContextSensitivePriorityCompare>(first, last, val, comp) -- insertion-sort step: a new front element shifts the whole sorted run, otherwise an unguarded insert
// Retail: Fable.exe (TLC, VC7.1) @ 0x00594946, 95 bytes, `ret 0Ch` (`/Gr` `__fastcall`: first in ecx, last in edx; the
// 8-byte by-value val and the 4-byte comparator slot on the stack).
// Element: std::pair<long, CDefPointer<const CContextSensitiveItemDef> > (8 bytes) with out-of-line copy ctor
// 0x00592DFB, assignment 0x0059308A and destructor 0x005930F3 (the callee destroys its by-value val); ordered by
// CContextSensitivePriorityCompare::operator() const @ 0x005928A8 (landed). Callees: STLport `__copy_backward(first,
// last, result, const random_access_iterator_tag&, ptrdiff_t*)` @ 0x005930C4 (`copy_backward` and its pointer
// dispatch inline), `__unguarded_linear_insert(last, val, comp)` @ 0x00593924 (this chunk).
// Only caller: the STLport `__insertion_sort` loop at 0x00594B7B.
// Label: the catalog "PriorityQueue_InsertSorted" is descriptive: the body is STLport 4.x `__linear_insert` verbatim:
// `if (comp(val, *first)) { copy_backward(first, last, last + 1); *first = val; } else __unguarded_linear_insert(last,
// val, comp);` -- the `random_access_iterator_tag` temporary homed in the high byte of the empty comparator's slot
// (`lea eax,[ebp+13h]`), the null distance pointer pushed as `0`.
// Shape: first in edi, last in esi. Frame-pointer size TU: `optimize("y", off)` + `optimize("s", on)`.
// 0x005930C4 is called under the home row's own name.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_SORT_INTERNALS
#define FABLE_RETAIL_STLP_SORT_COPY_BACKWARD_FORCEINLINE
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CDefPointer.h"
#include "engine/CContextSensitivePriorityCompare.h"
#pragma optimize("s", on)
class CContextSensitiveItemDef;
typedef std::pair<long, CDefPointer<const CContextSensitiveItemDef> > CPriorityDefPair;
template void FABLE_FASTCALL std::__linear_insert(CPriorityDefPair*, CPriorityDefPair*, CPriorityDefPair, CContextSensitivePriorityCompare);
