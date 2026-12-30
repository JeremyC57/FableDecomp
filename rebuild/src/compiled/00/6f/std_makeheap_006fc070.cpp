// std::__make_heap over the event lists of the animation events (pairs of a key and a CSmallVector<NAnimationEvents::CEvent, 32>), sorted by CKeyPairCompareLess
// Leaf: ??$__make_heap@PAU?$pair@KV?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@@std@@V?$CKeyPairCompareLess@KV?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@@@U12@H@std@@YIXPAU?$pair@KV?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@@0@0V?$CKeyPairCompareLess@KV?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@@@0PAH@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006FC070, 114 bytes.
// Name: STLport 4.6 _heap.c. The earlier name was a global function on local types.
// The body of CSmallVector::Copy is visible (FABLE_RETAIL_CSMALLVECTOR_RESIZE_NOINLINE): only then does the compiler keep the key in a register over the calls, as Fable.exe does.
#define FABLE_RETAIL_STLP_HEAP
#define FABLE_RETAIL_STLP_MAKE_HEAP_BODY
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
template void __fastcall std::__make_heap(KeyedEvents*, KeyedEvents*, KeyedEventsLess, KeyedEvents*, int*);
