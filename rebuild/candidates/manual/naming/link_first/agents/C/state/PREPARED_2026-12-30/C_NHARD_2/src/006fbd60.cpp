// std::__adjust_heap over the event lists of the animation events (pairs of a key and a CSmallVector<NAnimationEvents::CEvent, 32>), sorted by CKeyPairCompareLess
// Flags: /Gr
// Leaf: ??$__adjust_heap@PAU?$pair@KV?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@@std@@HU12@V?$CKeyPairCompareLess@KV?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@@@@std@@YIXPAU?$pair@KV?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@@0@HHU10@V?$CKeyPairCompareLess@KV?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006FBD60, 209 bytes.
// Name: STLport 4.6 _heap.c; the callers are __make_heap 0x006FC070, __pop_heap 0x006FBFD0 and sort_heap 0x006FCB90.
// The body of CSmallVector::Copy is visible (FABLE_RETAIL_CSMALLVECTOR_RESIZE_NOINLINE): only then does the compiler keep the key in a register over the calls, as Fable.exe does.
#define FABLE_RETAIL_STLP_DECAL_HEAP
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
template void __fastcall std::__adjust_heap(KeyedEvents*, int, int, KeyedEvents, KeyedEventsLess);
