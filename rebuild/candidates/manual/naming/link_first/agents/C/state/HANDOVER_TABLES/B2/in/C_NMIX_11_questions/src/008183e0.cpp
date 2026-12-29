// std::__insertion_sort<THitLocationIntersectionElement*, THitLocationIntersectionElementPred>(first, last, comp) -- insertion sort of the 32-byte hit-location records, by key
// Leaf: ??$__insertion_sort@PAUTHitLocationIntersectionElement@?A0xb00e16cd@@UTHitLocationIntersectionElementPred@2@@std@@YIXPAUTHitLocationIntersectionElement@?A0xb00e16cd@@0UTHitLocationIntersectionElementPred@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x008183E0, 103 bytes, `ret 4`.
// Callee: __linear_insert 0x00818240. Callers: __partial_sort 0x00818450 and sort 0x00818C20 (two calls each).
#define FABLE_RETAIL_STLP_INSERTION_SORT_BODY
#include "stlport/fable_containers.h"
#include "engine/THitLocationIntersectionElement.h"

template void __fastcall std::__insertion_sort(THitLocationIntersectionElement*, THitLocationIntersectionElement*,
    THitLocationIntersectionElementPred);
