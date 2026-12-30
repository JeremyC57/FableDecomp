// Leaf: ??$__copy@PAVCMapInfo@@PAV1@H@std@@YIPAVCMapInfo@@PAV1@00ABUrandom_access_iterator_tag@0@PAH@Z
// CMapInfo * std::__copy<CMapInfo *, CMapInfo *, int>(CMapInfo *, CMapInfo *, CMapInfo *, std::random_access_iterator_tag const &, int *) -- counted forward copy, returns the advanced result
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005150E0, oracle length 67 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; mov esi,ecx ; sub edx,esi ; (divide by 72) ; test eax,eax ; jle Z ; push ebx ; push edi ; mov edi,[result] ; mov ebx,eax ; L: push esi ; mov ecx,edi ; call CMapInfo::operator= ; add esi,0x48 ; add edi,0x48 ; dec ebx ; jne L ; mov eax,edi ; pop edi ; pop ebx ; pop esi ; ret 0Ch ; Z: mov eax,[result] ; pop esi ; ret 0Ch
// SGI-STL `__copy(first, last, result, random_access_iterator_tag, Distance*)` for 72-byte
// elements with an out-of-line copy-assignment operator @ 0x00513BF0: the signed element count
// is computed once, each element is assigned (`*result = *first`) and the advanced result is
// returned. /Gr TU (__fastcall: first in ecx, last in edx, result + two tags on the stack).
// The manifest label (`_Copy_impl<...>`) is propagated from Dinkumware. One of 12 bodies.
// Name: all nine call sites hand over a CMapInfo* range (0x0051A350 and 0x0051B770 erase one); no caller has a const range.
// TU: VC7.1 emits it as a pick-any COMDAT in the landed row 0x00519CD0 (stdvectorCMapInfo_MrangeinsertconstCMapInfo_00519cd0.cpp), whose unit
//   compiles the function from an in-class or header-inline body; no row is edited for it. Included below with no code of
//   its own (the Option S thin home, EXTRA_RULES 2026-12-19 night; the 0x004FB310 precedent). Option S: one retail compiland.
#include "../src/compiled/00/51/stdvectorCMapInfo_MrangeinsertconstCMapInfo_00519cd0.cpp"
