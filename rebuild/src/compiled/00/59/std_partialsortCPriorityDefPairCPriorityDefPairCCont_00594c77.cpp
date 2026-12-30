// std::__partial_sort<CPriorityDefPair*, CPriorityDefPair, CContextSensitivePriorityCompare>(first, middle, last, T*, comp) -- heap-select the best [first, middle) context-sensitive items out of [first, last), then heap-sort them
// Leaf: ??$__partial_sort@PAU?$pair@JV?$CDefPointer@$$CBVCContextSensitiveItemDef@@@@@std@@U12@VCContextSensitivePriorityCompare@@@std@@YIXPAU?$pair@JV?$CDefPointer@$$CBVCContextSensitiveItemDef@@@@@0@000VCContextSensitivePriorityCompare@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00594C77, 91 bytes, `ret 0Ch` (`/Gr` `__fastcall`: first in ecx, middle in edx;
// last, the unused value-type pointer and the 4-byte comparator slot on the stack).
// Element: std::pair<long, CDefPointer<const CContextSensitiveItemDef> > (8 bytes), its out-of-line copy ctor
// pair(const pair&) @ 0x00592DFB building each by-value `_Tp(*i)` in its argument slot; ordered by
// CContextSensitivePriorityCompare::operator() const @ 0x005928A8 (landed). Callees: make_heap(first, last, comp)
// @ 0x005949A5 (forwards to `__make_heap` 0x00594706, this chunk), `__pop_heap(first, last, result, value, comp,
// ptrdiff_t*)` @ 0x005946B2, sort_heap(first, last, comp) @ 0x00594B8D.
// Only caller: partial_sort(first, middle, last, comp) @ 0x00594DE2, the depth-limit fallback of the STLport
// `__introsort_loop` @ 0x00594E4D (this chunk).
// Label: the catalog "Heap_Sort_CContextSensitive" is descriptive: the body is STLport 4.x `__partial_sort`
// verbatim: `make_heap(first, middle, comp); for (i = middle; i < last; ++i) if (comp(*i, *first)) __pop_heap(first,
// middle, i, _Tp(*i), comp, _STLP_DISTANCE_TYPE(first, _RandomAccessIter)); sort_heap(first, middle, comp);`.
// Shape: first in ebx, middle in esi, i in edi (a rotated `i < last` loop); the comparator slot is pushed by value to
// each callee. Frame-pointer size TU: `optimize("y", off)` + `optimize("s", on)`.
#define FABLE_RETAIL_STLP_PARTIAL_SORT_BODY
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "stlport/fable_containers.h"
#include "engine/CDefPointer.h"
#include "engine/CContextSensitivePriorityCompare.h"
class CContextSensitiveItemDef;
typedef std::pair<long, CDefPointer<const CContextSensitiveItemDef> > CPriorityDefPair;
#pragma optimize("s", on)
template void __fastcall std::__partial_sort<std::pair<long, CDefPointer<CContextSensitiveItemDef const> > *, std::pair<long, CDefPointer<CContextSensitiveItemDef const> >, CContextSensitivePriorityCompare>(std::pair<long, CDefPointer<CContextSensitiveItemDef const> > *, std::pair<long, CDefPointer<CContextSensitiveItemDef const> > *, std::pair<long, CDefPointer<CContextSensitiveItemDef const> > *, std::pair<long, CDefPointer<CContextSensitiveItemDef const> > *, CContextSensitivePriorityCompare);
