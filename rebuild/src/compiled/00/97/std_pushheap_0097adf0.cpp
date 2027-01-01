// std::__push_heap(CThing** first, int hole, int top, CThing* value, `anonymous namespace'::CThingCompare_InDirectionOfAndNearestToHeuristicBitch comp) -- heap sift-up of thing pointers under the in-direction-and-nearest comparator
// Leaf: ??$__push_heap@PAPAVCThing@@HPAV1@VCThingCompare_InDirectionOfAndNearestToHeuristicBitch@?A0x1d72d2e2@@@std@@YIXPAPAVCThing@@HHPAV1@VCThingCompare_InDirectionOfAndNearestToHeuristicBitch@?A0x1d72d2e2@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0097ADF0, 97 bytes, `ret 0x18`.
// Label correction: the catalog "_Push_heap<float*,int,float,std::less<float>>" is propagated; the
// predicate called here is CThingCompare_InDirectionOfAndNearestToHeuristicBitch::operator()(CThing*,
// CThing*) @ 0x0097ABF0 (manifest), so the heap holds CThing pointers.
// Link-time __fastcall (/Gr algorithm TU): first in ecx, hole in edx, then top, the pointer value
// and the 16-byte comparator by value (4 + 4 + 16 = 0x18).  The comparator reads four floats at
// +0..+0xC (0x0097ABF0: a 2D origin and a 2D direction); its operator() is out of line (`this` = the
// comparator slot, `push value ; push parent`).
// Shape: SGI/STLport `__push_heap`; the drop is tail-duplicated into both exits (as 0x005140A0).
// Identity: the caller std::__adjust_heap 0x0097AF70 binds this address as ??$__push_heap@PAPAVCThing@@HPAV1@VCThingCompare_InDirectionOfAndNearestToHeuristicBitch@?A0x...@@@std@@ (naming wave 14; the global `_Push_heap` was a stand-in).
// Option S thin row: the function is instantiated by ProcessCoverThingList, in the unit 0x0097AAE0 included below; no code of its own.
#include "../src/compiled/00/97/CAIStateGroupCreatureTakeCover_ProcessCoverThingList_0097aae0.cpp"
