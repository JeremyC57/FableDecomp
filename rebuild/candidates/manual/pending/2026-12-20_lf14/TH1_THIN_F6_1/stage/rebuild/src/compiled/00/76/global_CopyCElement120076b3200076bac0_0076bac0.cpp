// Leaf: ??$__copy@PAV?$vector@UAttackParticleAndEndPoints@@V?$allocator@UAttackParticleAndEndPoints@@@std@@@std@@PAV12@H@std@@YIPAV?$vector@UAttackParticleAndEndPoints@@V?$allocator@UAttackParticleAndEndPoints@@@std@@@0@PAV10@00ABUrandom_access_iterator_tag@0@PAH@Z
// std::vector<AttackParticleAndEndPoints, std::allocator<AttackParticleAndEndPoints>> * std::__copy<std::vector<AttackParticleAndEndPoints, std::allocator<AttackParticleAndEndPoin... -- counted forward copy, returns the advanced result
//   Was the stand-in label: SGI __copy<CElement12_0076b320*> (random-access, 12-byte elements assigned through operator= @ 0x0076B320) -- counted forward copy, returns the advanced result
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0076BAC0, oracle length 66 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; mov esi,ecx ; sub edx,esi ; (divide by 12) ; test eax,eax ; jle Z ; push ebx ; push edi ; mov edi,[result] ; mov ebx,eax ; L: push esi ; mov ecx,edi ; call CElement12_0076b320::operator= ; add esi,0xc ; add edi,0xc ; dec ebx ; jne L ; mov eax,edi ; pop edi ; pop ebx ; pop esi ; ret 0Ch ; Z: mov eax,[result] ; pop esi ; ret 0Ch
// SGI-STL `__copy(first, last, result, random_access_iterator_tag, Distance*)` for 12-byte
// elements with an out-of-line copy-assignment operator @ 0x0076B320: the signed element count
// is computed once, each element is assigned (`*result = *first`) and the advanced result is
// returned. /Gr TU (__fastcall: first in ecx, last in edx, result + two tags on the stack).
// The manifest label (`_Copy_impl<...>`) is propagated from Dinkumware. One of 12 bodies.
// TU: VC7.1 emits ??$__copy@PAV?$vector@UAttackParticleAndEndPoints@@V?$allocator@UAttackParticleAndEndPoints@@@std@@@std@@PAV12@H@std@@YIPAV?$vector@UAttackParticleAndEndPoints@@V?$allocator@UAttackParticleAndEndPoints@@@std@@@0@PAV10@00ABUrandom_access_iterator_tag@0@PAH@Z as a pick-any COMDAT in the landed row 0x00768210 (CTCObjectAugmentations_CopyAugmentationDataFromThing_00768210.cpp), whose unit
//   compiles the function from an in-class or header-inline body; no row is edited for it. Included below with no code of
//   its own (the Option S thin home, EXTRA_RULES 2026-12-19 night; the 0x004FB310 precedent). Option S: one retail compiland.
#include "../src/compiled/00/76/CTCObjectAugmentations_CopyAugmentationDataFromThing_00768210.cpp"
