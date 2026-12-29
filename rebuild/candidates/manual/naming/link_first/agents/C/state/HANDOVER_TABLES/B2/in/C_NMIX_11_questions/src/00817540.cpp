// std::__unguarded_insertion_sort_aux<THitLocationIntersectionElement*, THitLocationIntersectionElement, THitLocationIntersectionElementPred>(first, last, _Tp*, comp) -- insertion sort without a lower bound of the 32-byte hit-location records, by key
// Leaf: ??$__unguarded_insertion_sort_aux@PAUTHitLocationIntersectionElement@?A0xdf1ba0cb@@U12@UTHitLocationIntersectionElementPred@2@@std@@YIXPAUTHitLocationIntersectionElement@?A0xdf1ba0cb@@00UTHitLocationIntersectionElementPred@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00817540, 133 bytes, `ret 8`. No callees.
// Types: Ego_r.pdb has the record (key +0, hit_location +4, intersection_pos +8, outward_normal +0x14) and the empty predicate in an unnamed namespace.
// Shape: the loop starts at first and has no test against *first. C3DVector has a user copy constructor, so the record is copied member by member into the value,
//   while its assignment is one block of eight dwords.
#define FABLE_RETAIL_STLP_UNGUARDED_INSERTION_SORT_AUX_BODY
#define FABLE_RETAIL_STLP_SORT_INTERNALS
#define FABLE_RETAIL_STLP_UNGUARDED_LINEAR_INSERT_BODY
#include "stlport/fable_containers.h"
#include "engine/THitLocationIntersectionElement.h"

template void __fastcall std::__unguarded_insertion_sort_aux(THitLocationIntersectionElement*, THitLocationIntersectionElement*,
    THitLocationIntersectionElement*, THitLocationIntersectionElementPred);
