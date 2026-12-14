// std::__partial_sort(SThingEntry* first, SThingEntry* middle, SThingEntry* last, SThingEntry*, CKeyPairCompareLess comp) -- STLport heap-based partial sort of (long, CIntelligentPointer<CThing>) pairs: heap [first, middle), pop in smaller tail elements, sort the heap
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006A3BF0, length 123 bytes (+ int3 padding), `ret 0Ch`.
// Callees: std::__make_heap @ 0x006A3520, std::__pop_heap @ 0x006A34A0 (both this chunk), std::sort_heap @ 0x006A38C0
//   (landed), CBaseIntelligentPointer ctor @ 0x00A01B10, ::GetPItem @ 0x00A01B50, ::SetPItem @ 0x00A01B90;
//   CIntelligentPointer<CThing> vtable 0x01238C6C.
// Identity: the introsort fallback of the CVectorMap<long, CIntelligentPointer<CThing>> sort. The catalog's
//   "Heap_BuildHeap" is a descriptive auto label; the body is STLport's `__partial_sort(__first, __middle, __last,
//   _Tp*, __comp)`: make_heap (inline, forwarding null value/distance pointers), the pop loop over `__i < __last`
//   with `_Tp(*__i)` built in the argument area, then sort_heap.
// Shape: /Gr TU (__fastcall: first ecx, middle edx; last, the unused _Tp* and the comparator on the stack); the
//   comparator word is held in esi and reloaded from its slot after each __pop_heap call.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/006a3bf0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??$__partial_sort@PAU?$pair@JV?$CIntelligentPointer@VCThing@@@@@std@@U12@V?$CKeyPairCompareLess@JV?$CIntelligentPointer@VCThing@@@@@@@std@@YIXPAU?$pair@JV?$CIntelligentPointer@VCThing@@@@@0@000V?$CKeyPairCompareLess@JV?$CIntelligentPointer@VCThing@@@@@@@Z
// Flags: /O2 /Oy /W3 /Gr
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_ORIGINAL_CHAIN
#define FABLE_RETAIL_STLP_PARTIAL_SORT_BODY
#define FABLE_RETAIL_STLP_PARTIAL_SORT_INLINE_MAKE_HEAP
#include "rebuild_abi.h"
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThing.h"
#include "engine/CVectorMap.h"

typedef CIntelligentPointer<CThing> Handle;
typedef std::pair<long, Handle> Entry;
typedef CKeyPairCompareLess<long, Handle> Compare;
template void __fastcall std::__partial_sort(Entry*, Entry*, Entry*, Entry*, Compare);
