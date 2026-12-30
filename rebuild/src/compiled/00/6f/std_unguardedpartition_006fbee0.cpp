// std::__unguarded_partition(SKeyedEvents* first, SKeyedEvents* last, SKeyedEvents pivot, CKeyPairCompareLess comp)
// Leaf: ??$__unguarded_partition@PAU?$pair@KV?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@@std@@U12@V?$CKeyPairCompareLess@KV?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@@@@std@@YIPAU?$pair@KV?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@@0@PAU10@0U10@V?$CKeyPairCompareLess@KV?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006FBEE0, 190 bytes, `ret 0x10` (/Gr: first, last in ecx/edx; pivot by value).
// Label correction: catalog "std_quicksort_Partition" -> std::__unguarded_partition of the keyed event vector.
// Callees: CSmallVector::Copy 0x006FB5C0 (assignments), operator delete[] 0x00BFEB1C (temporaries' destructors).
// Shape: SGI loop `for (;;) { while (comp(*first, pivot)) ++first; --last; while (comp(pivot, *last)) --last; if
//   (!(first < last)) return first; iter_swap(first, last); ++first; }` with an inline swap through a named temporary
//   and the CSmallVector `Clear()` destructor.
#define FABLE_RETAIL_STLP_SORT_INTERNALS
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
template KeyedEvents* __fastcall std::__unguarded_partition(KeyedEvents*, KeyedEvents*, KeyedEvents, KeyedEventsLess);
