// std::__partial_sort over the event lists of the animation events (pairs of a key and a CSmallVector<NAnimationEvents::CEvent, 32>), sorted by CKeyPairCompareLess
// Leaf: ??$__partial_sort@PAU?$pair@KV?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@@std@@U12@V?$CKeyPairCompareLess@KV?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@@@@std@@YIXPAU?$pair@KV?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@@0@000V?$CKeyPairCompareLess@KV?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006FCEA0, 111 bytes.
// Name: STLport 4.6 _algo.c; the caller is __introsort_loop 0x006FD1E0. The earlier name was a global function on local types.
// The body of CSmallVector::Copy is visible (FABLE_RETAIL_CSMALLVECTOR_RESIZE_NOINLINE), as in the other rows of this list.
// Callees: __make_heap 0x006FC070 (from the inline make_heap), CSmallVector::Copy 0x006FB5C0, __pop_heap 0x006FBFD0, sort_heap 0x006FCB90.
#define FABLE_RETAIL_STLP_PARTIAL_SORT_BODY
#define FABLE_RETAIL_STLP_PARTIAL_SORT_INLINE_MAKE_HEAP
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_ANIMATION_EVENTS_LOAD_PASS29
#define FABLE_RETAIL_CSMALLVECTOR_RESIZE_NOINLINE
#include "stlport/fable_containers.h"
#include "engine/NAnimationEvents_CEvent.h"
#include "engine/CSmallVector.h"
#include "engine/CVectorMap.h"

typedef CSmallVector<NAnimationEvents::CEvent, 32> Events;
typedef std::pair<unsigned long, Events> KeyedEvents;
typedef CKeyPairCompareLess<unsigned long, Events> KeyedEventsLess;
template void __fastcall std::__partial_sort(KeyedEvents*, KeyedEvents*, KeyedEvents*, KeyedEvents*, KeyedEventsLess);
