// std::sort<THitLocationIntersectionElement*, THitLocationIntersectionElementPred>(first, last, comp) -- sorts the 32-byte hit-location records by key
// Leaf: ??$sort@PAUTHitLocationIntersectionElement@?A0xf558f7e1@@UTHitLocationIntersectionElementPred@2@@std@@YIXPAUTHitLocationIntersectionElement@?A0xf558f7e1@@0UTHitLocationIntersectionElementPred@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00818C20, 115 bytes, `ret 4`.
// Callees: __introsort_loop 0x00818B00, __insertion_sort 0x008183E0 (two calls), __unguarded_insertion_sort_aux 0x00817540.
// Shape: STLport 4.6: __introsort_loop to depth 2 * __lg(n), then __final_insertion_sort in line (threshold 16).
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_STLP_SORT_FASTCALL_BODY
#include "stlport/fable_containers.h"
#include "engine/THitLocationIntersectionElement.h"

template void __fastcall std::sort(THitLocationIntersectionElement*, THitLocationIntersectionElement*,
    THitLocationIntersectionElementPred);
