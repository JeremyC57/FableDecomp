// std::__pop_heap(SThingEntry* first, SThingEntry* last, SThingEntry* result, SThingEntry val, CKeyPairCompareLess comp, int*) -- STLport pop step: move the heap top to result, then re-heap [first, last) around val
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006A34A0, length 126 bytes (+ int3 padding), `ret 18h`.
// Callees: std::__adjust_heap @ 0x006A3300 (landed as `_Adjust_heap`), CBaseIntelligentPointer ctor @ 0x00A01B10,
//   ::GetPItem @ 0x00A01B50, ::SetPItem @ 0x00A01B90, ::~CBaseIntelligentPointer @ 0x00A01C10; vtable 0x01238C6C.
// Identity: called by the landed sort_heap 0x006A38C0 (whose header names this address `__pop_heap`, `ret 18h`)
//   and by __partial_sort 0x006A3BF0. The catalog's "Heap_PopAndSiftDown" is a descriptive auto label; the body is
//   STLport's `*__result = *__first; __adjust_heap(__first, _Distance(0), _Distance(__last - __first), __val, __comp);`.
// Element: pair<long, CIntelligentPointer<CThing> > (landed _Adjust_heap model): operator= = key move +
//   SetPItem(other.GetPItem()); the by-value copy of val is built in the argument area by the pair's implicit
//   copy constructor (key, then CIntelligentPointer's user copy ctor: base ctor, vtable store, Get/SetPItem).
// Shape: /Gr TU (__fastcall: first ecx, last edx; result, the 12-byte val, the empty comparator and the unused
//   Distance* on the stack); arguments are built right to left (comp, val, then the /12 length, hole 0 in edx).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/006a34a0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??$__pop_heap@PAU?$pair@JV?$CIntelligentPointer@VCThing@@@@@std@@U12@V?$CKeyPairCompareLess@JV?$CIntelligentPointer@VCThing@@@@@@H@std@@YIXPAU?$pair@JV?$CIntelligentPointer@VCThing@@@@@0@00U10@V?$CKeyPairCompareLess@JV?$CIntelligentPointer@VCThing@@@@@@PAH@Z
// Flags: /O2 /Oy /W3 /Gr
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_ORIGINAL_CHAIN
#define FABLE_RETAIL_STLP_HEAP
#include "rebuild_abi.h"
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThing.h"
#include "engine/CVectorMap.h"

typedef CIntelligentPointer<CThing> Handle;
typedef std::pair<long, Handle> Entry;
typedef CKeyPairCompareLess<long, Handle> Compare;
template void __fastcall std::__pop_heap(Entry*, Entry*, Entry*, Entry, Compare, int*);
