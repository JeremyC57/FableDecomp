// Leaf: ??$__copy_backward@PAV?$CArray@VC3DVector@@@@PAV1@H@std@@YIPAV?$CArray@VC3DVector@@@@PAV1@00ABUrandom_access_iterator_tag@0@PAH@Z
// CArray<C3DVector> * std::__copy_backward<CArray<C3DVector> *, CArray<C3DVector> *, int>(CArray<C3DVector> *, CArray<C3DVector> *, CArray<C3DVector> *, std::random_access_iterato... -- counted backward copy, returns the moved-back result
//   Was the stand-in label: SGI __copy_backward<CElement12_0075b8d0*> (12-byte elements, out-of-line operator= @ 0x0075B8D0) -- counted backward copy, returns the moved-back result
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BCD850, oracle length 66 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; mov esi,edx ; sub edx,ecx ; (divide by 12) ; test eax,eax ; jle Z ; push ebx ; push edi ; mov edi,[result] ; mov ebx,eax ; L: sub esi,0xc ; sub edi,0xc ; push esi ; mov ecx,edi ; call operator= ; dec ebx ; jne L ; mov eax,edi ; pop edi ; pop ebx ; pop esi ; ret 0Ch ; Z: mov eax,[result] ; pop esi ; ret 0Ch
// SGI-STL `__copy_backward(first, last, result, random_access_iterator_tag, Distance*)` for
// 12-byte elements: `for (n = last - first; n > 0; --n) *--result = *--last;` and the moved-back
// result is returned. /Gr TU (__fastcall: first in ecx, last in edx, result + two tags on the
// stack, `ret 0Ch`). Each element is assigned through the out-of-line operator= @ 0x0075B8D0. The manifest
// label (`_Move_backward` / `_Copy_backward`) is propagated from Dinkumware. One of 9 bodies.
// TU: VC7.1 emits ??$__copy_backward@PAV?$CArray@VC3DVector@@@@PAV1@H@std@@YIPAV?$CArray@VC3DVector@@@@PAV1@00ABUrandom_access_iterator_tag@0@PAH@Z as a pick-any COMDAT in the landed row 0x00BCDCA0 (stdvector_Mfillinsert_00bcdca0.cpp), whose unit
//   compiles the function from an in-class or header-inline body; no row is edited for it. Included below with no code of
//   its own (the Option S thin home, EXTRA_RULES 2026-12-19 night; the 0x004FB310 precedent). Option S: one retail compiland.
#include "../src/compiled/00/bc/stdvector_Mfillinsert_00bcdca0.cpp"
