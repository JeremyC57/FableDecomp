// CTCSkeletalMorph::CSkeletalMorph * std::__uninitialized_copy<CTCSkeletalMorph::CSkeletalMorph *, CTCSkeletalMorph::CSkeletalMorph *>(CTCSkeletalMorph::CSkeletalMorph *, CTCSkele... -- 12-byte {word, CCharString, word} records: word, string copy, word, return the end
//   Was the stand-in label: std::__uninitialized_copy(const SNamedRecord0C* first, const SNamedRecord0C* last, SNamedRecord0C* result, const __false_type&) -- 12-byte {word, CCharString, word} re...
// Leaf: ??$__uninitialized_copy@PAVCSkeletalMorph@CTCSkeletalMorph@@PAV12@@std@@YIPAVCSkeletalMorph@CTCSkeletalMorph@@PAV12@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00786DA0, length 60 bytes, `ret 8`.
// Element: 12 bytes = a dword +0, a CCharString +4 and a dword +8 (implicit copy constructor: the first word, the
// out-of-line string copy, the last word). Several PDB records share the layout; the owner is not established
// (caller 0x00787380, a vector reallocation): descriptive names.
// Callees: CCharString::CCharString(const CCharString&) @ 0x0099EC30.
// in ecx, last in edx, result and the empty tag reference on the stack, `ret 8`): `for (; first != last; ++first,
// ++cur) _Construct(&*cur, *first);` -- a bottom-tested loop behind the `first == last` test, the placement new
// null-tests the destination, the advanced result is returned in eax.
// Label correction: the catalog's `_Uninit_copy<_Vector_const_iterator<_Vector_val<unsigned int,allocator<unsigned int> > >,
// unsigned int*,allocator<unsigned int> >` is a Dinkumware name propagated over all 40 rows of this chunk; retail's STL
// is STLport 4.x and the `ret 8`, the element stride and the placement null test name this body.
// TU: VC7.1 emits ??$__uninitialized_copy@PAVCSkeletalMorph@CTCSkeletalMorph@@PAV12@@std@@YIPAVCSkeletalMorph@CTCSkeletalMorph@@PAV12@00ABU__false_type@0@@Z as a pick-any COMDAT in the landed row 0x00787380 (stdvector_Minsertoverflow_00787380.cpp), whose unit
//   compiles the function from an in-class or header-inline body; no row is edited for it. Included below with no code of
//   its own (the Option S thin home, EXTRA_RULES 2026-12-19 night; the 0x004FB310 precedent). Option S: one retail compiland.
#include "../src/compiled/00/78/stdvector_Minsertoverflow_00787380.cpp"
