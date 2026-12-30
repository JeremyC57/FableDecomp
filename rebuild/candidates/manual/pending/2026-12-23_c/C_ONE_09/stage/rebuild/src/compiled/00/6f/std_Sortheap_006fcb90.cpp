// std::sort_heap over the event lists of the animation events (pairs of a key and a CSmallVector<NAnimationEvents::CEvent, 32>), sorted by CKeyPairCompareLess
// Leaf: ??$sort_heap@PAU?$pair@KV?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@@std@@V?$CKeyPairCompareLess@KV?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@@@@std@@YIXPAU?$pair@KV?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@@0@0V?$CKeyPairCompareLess@KV?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006FCB90, 238 bytes.
// Name: STLport 4.6 _heap.h; Ego_d.pdb and FableWin.pdb have sort_heap for these types; the caller is __partial_sort 0x006FCEA0. The earlier name _Sort_heap was made up.
// The body of CSmallVector::Copy is visible (FABLE_RETAIL_CSMALLVECTOR_RESIZE_NOINLINE): only then does the compiler keep the key in a register over the calls, as Fable.exe does.
#define FABLE_RETAIL_STLP_SORT_HEAP_BODY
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
template void __fastcall std::sort_heap(KeyedEvents*, KeyedEvents*, KeyedEventsLess);
