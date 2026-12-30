// std::__linear_insert(std::pair<long, CIntelligentPointer<CThing> >* first, std::pair<long, CIntelligentPointer<CThing> >* last, std::pair<long, CIntelligentPointer<CThing> > val, CKeyPairCompareLess comp) -- STLport insertion of val at last: a new minimum shifts the whole prefix up one slot, otherwise the unguarded insert
// Leaf: ??$__linear_insert@PAU?$pair@JV?$CIntelligentPointer@VCThing@@@@@std@@U12@V?$CKeyPairCompareLess@JV?$CIntelligentPointer@VCThing@@@@@@@std@@YIXPAU?$pair@JV?$CIntelligentPointer@VCThing@@@@@0@0U10@V?$CKeyPairCompareLess@JV?$CIntelligentPointer@VCThing@@@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006A3830, length 136 bytes (+ int3 padding), `ret 10h`.
// Callees: std::__copy_backward @ 0x006A2EB0, std::__unguarded_linear_insert
//   @ 0x006A2DC0 (this chunk), CBaseIntelligentPointer ctor @ 0x00A01B10, ::GetPItem @ 0x00A01B50, ::SetPItem
//   @ 0x00A01B90, ::~CBaseIntelligentPointer @ 0x00A01C10; CIntelligentPointer<CThing> vtable 0x01238C6C.
// Identity: called by __insertion_sort 0x006A3B90 with the element copied into the argument area. The catalog's
//   "Heap_InsertAndAdjust" is a descriptive auto label; the body is STLport's `__linear_insert` with the value
//   supplied by the caller (`if (__comp(__val, *__first)) { copy_backward(__first, __last, __last + 1);
//   *__first = __val; } else __unguarded_linear_insert(__last, __val, __comp);`).
// Element: pair<long, CIntelligentPointer<CThing> > (landed _Adjust_heap model).
// Shape: /Gr TU (__fastcall: first ecx, last edx). copy_backward is inline down to the random-access
//   `__copy_backward(first, last, result, random_access_iterator_tag(), (int*)0)`; the empty tag temporary is
//   homed in the dead comparator slot (`lea eax,[esp+1Ch]`). The else arm copies val into the argument area.
#include "fable_compiler.h"
class CThing;
class CBaseObject;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_STLP_SORT_INTERNALS
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
#include "engine/CVectorMap.h"
typedef std::pair<long, CIntelligentPointer<CThing> > TElem;
typedef CKeyPairCompareLess<long, CIntelligentPointer<CThing> > TLess;
template void __fastcall std::__linear_insert(TElem*, TElem*, TElem, TLess);
