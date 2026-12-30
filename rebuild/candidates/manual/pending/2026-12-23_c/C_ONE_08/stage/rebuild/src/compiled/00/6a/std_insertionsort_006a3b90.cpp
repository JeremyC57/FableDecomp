// std::__insertion_sort(std::pair<long, CIntelligentPointer<CThing> >* first, std::pair<long, CIntelligentPointer<CThing> >* last, CKeyPairCompareLess comp) -- STLport insertion sort of (long, CIntelligentPointer<CThing>) pairs: linear-insert every element after the first
// Leaf: ??$__insertion_sort@PAU?$pair@JV?$CIntelligentPointer@VCThing@@@@@std@@V?$CKeyPairCompareLess@JV?$CIntelligentPointer@VCThing@@@@@@@std@@YIXPAU?$pair@JV?$CIntelligentPointer@VCThing@@@@@0@0V?$CKeyPairCompareLess@JV?$CIntelligentPointer@VCThing@@@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006A3B90, length 88 bytes (+ int3 padding), `ret 4`.
// Callees: std::__linear_insert @ 0x006A3830 (this chunk), CBaseIntelligentPointer ctor @ 0x00A01B10, ::GetPItem
//   @ 0x00A01B50, ::SetPItem @ 0x00A01B90; CIntelligentPointer<CThing> vtable 0x01238C6C.
// Identity: called by the landed __final_insertion_sort 0x006A3D30 (whose header names 0x006A3B90
//   `__insertion_sort`). The catalog's "Heap_BuildHeapFromRange" is a descriptive auto label; the body is STLport's
//   `if (__first == __last) return; for (__i = __first + 1; __i != __last; ++__i) __linear_insert(__first, __i, *__i, __comp);`
//   (the value supplied by the caller, copied into the argument area by the pair's implicit copy constructor).
// Shape: /Gr TU (__fastcall: first ecx, last edx, the empty comparator on the stack and re-pushed per call).
#include "fable_compiler.h"
class CThing;
class CBaseObject;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_STLP_INSERTION_SORT_BODY
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
#include "engine/CVectorMap.h"
typedef std::pair<long, CIntelligentPointer<CThing> > TElem;
typedef CKeyPairCompareLess<long, CIntelligentPointer<CThing> > TLess;
template void __fastcall std::__insertion_sort(TElem*, TElem*, TLess);
