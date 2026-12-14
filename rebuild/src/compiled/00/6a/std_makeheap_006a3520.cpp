// std::__make_heap(SThingEntry* first, SThingEntry* last, CKeyPairCompareLess comp, SThingEntry*, int*) -- STLport make_heap body: sift every parent of the (long, CIntelligentPointer<CThing>) range down, last parent first
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006A3520, length 124 bytes, `ret 0Ch`.
// Callees: std::__adjust_heap @ 0x006A3300 (landed as `_Adjust_heap`), CBaseIntelligentPointer ctor @ 0x00A01B10,
//   ::GetPItem @ 0x00A01B50, ::SetPItem @ 0x00A01B90; CIntelligentPointer<CThing> vtable 0x01238C6C.
// Identity: called by __partial_sort 0x006A3BF0 as `make_heap(first, middle, comp)` (`push 0 ; push 0 ; push comp`:
//   the inline make_heap passes _STLP_VALUE_TYPE / _STLP_DISTANCE_TYPE null pointers). The catalog's
//   "Heap_Heapify" is a descriptive auto label.
// Element: pair<long, CIntelligentPointer<CThing> > (landed _Adjust_heap model); `_Tp(*(__first + __parent))` is
//   copy-constructed straight into the argument area (key, base ctor, vtable store, Get/SetPItem).
// Shape: /Gr TU (__fastcall: first ecx, last edx); `first` is homed in the `push ecx` frame word because ecx
//   carries the calls; len = (last - first) / 12 once (`cmp ebp,2 ; jl`), parent = (len - 2) / 2 (signed `cdq`
//   halving), the element pointer strength-reduced in ebx (`sub ebx,0Ch`).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/006a3520 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??$__make_heap@PAU?$pair@JV?$CIntelligentPointer@VCThing@@@@@std@@V?$CKeyPairCompareLess@JV?$CIntelligentPointer@VCThing@@@@@@U12@H@std@@YIXPAU?$pair@JV?$CIntelligentPointer@VCThing@@@@@0@0V?$CKeyPairCompareLess@JV?$CIntelligentPointer@VCThing@@@@@@0PAH@Z
// Flags: /O2 /Oy /W3 /Gr
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_ORIGINAL_CHAIN
#define FABLE_RETAIL_STLP_HEAP
#define FABLE_RETAIL_STLP_MAKE_HEAP_BODY
#include "rebuild_abi.h"
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThing.h"
#include "engine/CVectorMap.h"

typedef CIntelligentPointer<CThing> Handle;
typedef std::pair<long, Handle> Entry;
typedef CKeyPairCompareLess<long, Handle> Compare;
template void __fastcall std::__make_heap(Entry*, Entry*, Compare, Entry*, int*);
