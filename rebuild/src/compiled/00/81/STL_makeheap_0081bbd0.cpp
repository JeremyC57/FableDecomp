// void std::__make_heap<std::pair<unsigned long, CSkeletalMorphs::CEntry> *, CKeyPairCompareLess<unsigned long, CSkeletalMorphs::CEntry>, int, std::pair<unsigned long, CSkeletalMo... -- heapify a vector of (unsigned long, CRandomAppearanceMorph::CTextureMorph) pairs: sift every parent down from the last one to the root
//   Was the stand-in label: std::__make_heap(STextureMorphKeyPair* first, STextureMorphKeyPair* last, CKeyPairCompareLess comp, STextureMorphKeyPair*, int*) -- heapify a vector of (unsigned long,...
// Leaf: ??$__make_heap@PAU?$pair@KVCEntry@CSkeletalMorphs@@@std@@V?$CKeyPairCompareLess@KVCEntry@CSkeletalMorphs@@@@HU12@@std@@YIXPAU?$pair@KVCEntry@CSkeletalMorphs@@@0@0V?$CKeyPairCompareLess@KVCEntry@CSkeletalMorphs@@@@PAH0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0081BBD0, 101 bytes, `ret 0Ch` (link-time __fastcall /Gr TU: first in ecx, last in
//   edx, then the empty comparator and the value-type / distance-type tag pointers on the stack).
// Callee: __adjust_heap(first, parent, len, T(*(first + parent)), comp) @ 0x0081AC20 (manifest `_Adjust_heap<pair<unsigned
//   long,CRandomAppearanceMorph::CTextureMorph>*,...>`; it sifts with an UNSIGNED key compare, `jae`).
// Callers: 0x0081BF29 (make_heap front end) and 0x0081D598 (the 12-byte __partial_sort).
// Label: the catalog's "std_make_heap_12ByteElement" is descriptive; the body is STLport `__make_heap`.
// Identity: the 0x2AAAAAAB / sar 1 divide is the 12-byte stride: a 4-byte key and an 8-byte payload.
// TU: VC7.1 emits ??$__make_heap@PAU?$pair@KVCEntry@CSkeletalMorphs@@@std@@V?$CKeyPairCompareLess@KVCEntry@CSkeletalMorphs@@@@HU12@@std@@YIXPAU?$pair@KVCEntry@CSkeletalMorphs@@@0@0V?$CKeyPairCompareLess@KVCEntry@CSkeletalMorphs@@@@PAH0@Z as a pick-any COMDAT in the landed row 0x0081D580 (std_partialsortordinarySTLportalgorithmoveritsactual_0081d580.cpp), whose unit
//   compiles the function from an in-class or header-inline body; no row is edited for it. Included below with no code of
//   its own (the Option S thin home, EXTRA_RULES 2026-12-19 night; the 0x004FB310 precedent). Option S: one retail compiland.
#include "../src/compiled/00/81/std_partialsortordinarySTLportalgorithmoveritsactual_0081d580.cpp"
