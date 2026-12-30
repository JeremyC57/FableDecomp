// std::__unguarded_linear_insert over the event lists of the animation events (pairs of a key and a CSmallVector<NAnimationEvents::CEvent, 32>), sorted by CKeyPairCompareLess
// Leaf: ??$__unguarded_linear_insert@PAU?$pair@KV?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@@std@@U12@V?$CKeyPairCompareLess@KV?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@@@@std@@YIXPAU?$pair@KV?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@@0@U10@V?$CKeyPairCompareLess@KV?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006FB960, 88 bytes.
// Name: STLport 4.6 _algo.c; the callers are 0x006FBD10 and __linear_insert 0x006FC3E0.
// The body of CSmallVector::Copy is visible (FABLE_RETAIL_CSMALLVECTOR_RESIZE_NOINLINE): only then does the compiler keep the key in a register over the calls, as Fable.exe does.
#define FABLE_RETAIL_STLP_SORT_INTERNALS
#define FABLE_RETAIL_STLP_UNGUARDED_LINEAR_INSERT_BODY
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
template void __fastcall std::__unguarded_linear_insert(KeyedEvents*, KeyedEvents, KeyedEventsLess);
