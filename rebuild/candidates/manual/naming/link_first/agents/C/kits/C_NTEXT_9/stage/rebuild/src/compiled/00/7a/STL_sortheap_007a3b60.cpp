// std::sort_heap(CThing** first, CThing** last, CThingCompare_NearestToPos comp) -- STLport heap sort for the lightning target sort: pop the nearest-first heap's root to the back until one element remains
// Leaf: ??$sort_heap@PAPAVCThing@@VCThingCompare_NearestToPos@@@std@@YIXPAPAVCThing@@0VCThingCompare_NearestToPos@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007A3B60, 89 bytes (+ int3 padding to 96), __fastcall (/Gr algorithm TU:
//   first in ecx, last in edx; the 12-byte comparator on the stack), `ret 0Ch`.
// Form: as row 0x009326D0 (the same template function), the types as in row 0x0074F350, 0x007A3040, shared headers.
// Flags: none
#define FABLE_RETAIL_STLP_SORT_HEAP_BODY
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
class CThing;
#include "engine/CThingCompare_NearestToPos.h"
template void __fastcall std::sort_heap<CThing **, CThingCompare_NearestToPos>(CThing **, CThing **, CThingCompare_NearestToPos);
