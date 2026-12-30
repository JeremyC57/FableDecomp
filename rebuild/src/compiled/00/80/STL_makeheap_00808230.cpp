// void std::__make_heap<CIntelligentPointer<CThing> *, CDoNotUseBinaryPredicate, CIntelligentPointer<CThing>, int>(CIntelligentPointer<CThing> *, CIntelligentPointer<CThing> *, CDoNotUseBinaryPredicate, CIntelligentPointer<CThing> *, int *)
// Leaf: ??$__make_heap@PAV?$CIntelligentPointer@VCThing@@@@VCDoNotUseBinaryPredicate@?A0x1ca8e4a8@@V1@H@std@@YIXPAV?$CIntelligentPointer@VCThing@@@@0VCDoNotUseBinaryPredicate@?A0x1ca8e4a8@@0PAH@Z
// Flags: /O2 /Oy /W3 /Gr
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00808230, 102 bytes, /Gr `__fastcall` (first in ecx -- spilled to the
//   `push ecx` frame word, last in edx), the 4-byte predicate and the two type pointers on the stack, `ret 0Ch`.
// Name: STLport `__make_heap<CIntelligentPointer<CThing>*, CDoNotUseBinaryPredicate, CIntelligentPointer<CThing>, int>`
//   (the partial_sort front of the thing-pointer introsort); the catalog's "std_make_heap_Generic" is descriptive.
// Callees: STLport __adjust_heap(first, hole, len, value, comp) 0x00807520 (landed), CBaseIntelligentPointer ctor
//   0x00A01B10 / GetPItem 0x00A01B50 / SetPItem 0x00A01B90; CIntelligentPointer<CThing> vtable 0x01238C6C.
// Shape: STLport `if (last - first < 2) return; len = last - first; parent = (len - 2) / 2; for (;;) {
//   __adjust_heap(first, parent, len, _Tp(*(first + parent)), comp); if (parent == 0) return; parent--; }` -- the
//   value is copy-constructed in its argument slot (base ctor, vtable store, SetPItem(GetPItem())); `first + parent`
//   is strength-reduced to a pointer stepping down by 8.
// Name: the STLport function of this body; class and element names as in Ego_r.pdb / FableWin.pdb, whose library has the
//   counterpart (_X for STLport's __x).
// TU: Option S thin row: this function stands in the unit of 0x0080B4F0, its retail object file.
#include "../src/compiled/00/80/global_SortSElement80080b4f0_0080b4f0.cpp"
