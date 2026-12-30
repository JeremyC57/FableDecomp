// void std::sort_heap<CIntelligentPointer<CThing> *, CDoNotUseBinaryPredicate>(CIntelligentPointer<CThing> *, CIntelligentPointer<CThing> *, CDoNotUseBinaryPredicate)
// Leaf: ??$sort_heap@PAV?$CIntelligentPointer@VCThing@@@@VCDoNotUseBinaryPredicate@?A0x72dbe412@@@std@@YIXPAV?$CIntelligentPointer@VCThing@@@@0VCDoNotUseBinaryPredicate@?A0x72dbe412@@@Z
// Flags: /O2 /Oy /W3 /Gr
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00809700, 174 bytes, /Gr `__fastcall` (first in ecx, last in edx), the
//   4-byte predicate by value, `ret 4`; an `and esp,-8` aligned frame (the 8-byte pointer temporary in the loop).
// Name: STLport `sort_heap<CIntelligentPointer<CThing>*, `anonymous namespace'::CDoNotUseBinaryPredicate>` (the
//   partial_sort tail of the thing-pointer shuffle); the catalog's "_Sort_heap<CIntelligentPointer<CThing const>*,
//   bool (__fastcall*)(..)>" is propagated (the vtable stored is CIntelligentPointer<CThing>'s 0x01238C6C and the
//   callee is the coin-flip __adjust_heap).
// Callees: STLport __adjust_heap(first, hole, len, value, comp) 0x00807520 (landed), CBaseIntelligentPointer ctor
//   0x00A01B10 / GetPItem 0x00A01B50 / SetPItem 0x00A01B90 / dtor 0x00A01C10.
// Shape: STLport `while (last - first > 1) pop_heap(first, last--, comp);` with pop_heap -> __pop_heap_aux ->
//   __pop_heap all inlined: `_Tp val(*(last - 1)); *(last - 1) = *first; __adjust_heap(first, 0, (last - 1) - first,
//   val, comp);` -- val is a frame temporary (copy ctor: base ctor, vtable store, SetPItem(GetPItem())), copied again
//   into the callee's argument slot, and destroyed after the call.
// Name: the STLport function of this body; class and element names as in Ego_r.pdb / FableWin.pdb, whose library has the
//   counterpart (_X for STLport's __x).
// TU: Option S thin row: this function stands in the unit of 0x0080B4F0, its retail object file.
#include "../src/compiled/00/80/global_SortSElement80080b4f0_0080b4f0.cpp"
