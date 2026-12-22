// Leaf: ??$__copy_backward@PAU?$pair@KVCEntry@CSkeletalMorphs@@@std@@PAU12@H@std@@YIPAU?$pair@KVCEntry@CSkeletalMorphs@@@0@PAU10@00ABUrandom_access_iterator_tag@0@PAH@Z
// std::pair<unsigned long, CSkeletalMorphs::CEntry> * std::__copy_backward<std::pair<unsigned long, CSkeletalMorphs::CEntry> *, std::pair<unsigned long, CSkeletalMorphs::CEntry> *... -- counted backward copy, returns the moved-back result
//   Was the stand-in label: SGI __copy_backward<SElement12*> (12-byte elements) -- counted backward copy, returns the moved-back result
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00819720, oracle length 76 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; mov esi,edx ; sub edx,ecx ; (divide by 12) ; test eax,eax ; jle Z ; push ebx ; mov ecx,eax ; mov eax,[result] ; push edi ; L: sub esi,0xc ; sub eax,0xc ; dec ecx ; (block copy of 12 bytes from [esi] to [eax]) ; jne L ; pop edi ; pop ebx ; pop esi ; ret 0Ch ; Z: mov eax,[result] ; pop esi ; ret 0Ch
// SGI-STL `__copy_backward(first, last, result, random_access_iterator_tag, Distance*)` for
// 12-byte elements: `for (n = last - first; n > 0; --n) *--result = *--last;` and the moved-back
// result is returned. /Gr TU (__fastcall: first in ecx, last in edx, result + two tags on the
// stack, `ret 0Ch`). The POD copy is a block move through pointer registers. The manifest
// label (`_Move_backward` / `_Copy_backward`) is propagated from Dinkumware. One of 9 bodies.
// Other callers resolve through the alias table (owner decision 2026-12-21, rows with a third caller spelling; link-fix only): 0x0081BE80 keeps `?__copy_backward@std@@YIPAU?$pair@KUSPayload8@@@1@PAU21@00ABUrandom_access_iterator_tag@1@PAH@Z`.
//   The tracker keeps this row open until those callers are respelt to this name.
// TU: VC7.1 emits ??$__copy_backward@PAU?$pair@KVCEntry@CSkeletalMorphs@@@std@@PAU12@H@std@@YIPAU?$pair@KVCEntry@CSkeletalMorphs@@@0@PAU10@00ABUrandom_access_iterator_tag@0@PAH@Z as a pick-any COMDAT in the landed row 0x0081C5F0 (std_insertionsortordinarySTLportalgorithmoveritsactu_0081c5f0.cpp), whose unit
//   compiles the function from an in-class or header-inline body; no row is edited for it. Included below with no code of
//   its own (the Option S thin home, EXTRA_RULES 2026-12-19 night; the 0x004FB310 precedent). Option S: one retail compiland.
#include "../src/compiled/00/81/std_insertionsortordinarySTLportalgorithmoveritsactu_0081c5f0.cpp"
