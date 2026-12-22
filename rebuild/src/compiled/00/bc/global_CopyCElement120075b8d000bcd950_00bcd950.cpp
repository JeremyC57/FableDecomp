// Leaf: ??$__copy@PAV?$CArray@VC3DVector@@@@PAV1@H@std@@YIPAV?$CArray@VC3DVector@@@@PAV1@00ABUrandom_access_iterator_tag@0@PAH@Z
// CArray<C3DVector> * std::__copy<CArray<C3DVector> *, CArray<C3DVector> *, int>(CArray<C3DVector> *, CArray<C3DVector> *, CArray<C3DVector> *, std::random_access_iterator_tag con... -- counted forward copy, returns the advanced result
//   Was the stand-in label: SGI __copy<CElement12_0075b8d0*> (random-access, 12-byte elements assigned through operator= @ 0x0075B8D0) -- counted forward copy, returns the advanced result
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BCD950, oracle length 66 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; mov esi,ecx ; sub edx,esi ; (divide by 12) ; test eax,eax ; jle Z ; push ebx ; push edi ; mov edi,[result] ; mov ebx,eax ; L: push esi ; mov ecx,edi ; call CElement12_0075b8d0::operator= ; add esi,0xc ; add edi,0xc ; dec ebx ; jne L ; mov eax,edi ; pop edi ; pop ebx ; pop esi ; ret 0Ch ; Z: mov eax,[result] ; pop esi ; ret 0Ch
// SGI-STL `__copy(first, last, result, random_access_iterator_tag, Distance*)` for 12-byte
// elements with an out-of-line copy-assignment operator @ 0x0075B8D0: the signed element count
// is computed once, each element is assigned (`*result = *first`) and the advanced result is
// returned. /Gr TU (__fastcall: first in ecx, last in edx, result + two tags on the stack).
// The manifest label (`_Copy_impl<...>`) is propagated from Dinkumware. One of 9 bodies.
// TU: VC7.1 emits ??$__copy@PAV?$CArray@VC3DVector@@@@PAV1@H@std@@YIPAV?$CArray@VC3DVector@@@@PAV1@00ABUrandom_access_iterator_tag@0@PAH@Z as a pick-any COMDAT in the landed row 0x00BCDB10 (stdvector_erase_00bcdb10.cpp), whose unit
//   compiles the function from an in-class or header-inline body; no row is edited for it. Included below with no code of
//   its own (the Option S thin home, EXTRA_RULES 2026-12-19 night; the 0x004FB310 precedent). Option S: one retail compiland.
#include "../src/compiled/00/bc/stdvector_erase_00bcdb10.cpp"
