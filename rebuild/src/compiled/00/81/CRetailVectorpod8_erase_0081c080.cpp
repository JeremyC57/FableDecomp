// Leaf: ?erase@?$vector@VCEntry@CSkeletalMorphs@@V?$allocator@VCEntry@CSkeletalMorphs@@@std@@@std@@QAEPAVCEntry@CSkeletalMorphs@@PAV34@0@Z
// Name fix (PB1, kit PB1_TINST_2): self respelt from ?erase@CRetailVector_pod8@@QAEPAUSElement8@@PAU2@0@Z to ?erase@?$vector@VCEntry
//   @CSkeletalMorphs@@V?$allocator@VCEntry@CSkeletalMorphs@@@std@@@std@@QAEPAVCEntry@CSkeletalMorphs@@PAV34@0@Z, the STLport 4.6.2
//   member spelling over the element type the caller fixes (no PDB set names it at this address; descriptive_names line), which the
//   landed caller(s) already bind (wrong binding). The body is the shared STLport header's, emitted by an explicit instantiation
//   (grade MATCH at HEAD probe); the row-local model is retired. Element type stub CEntry (0x8 bytes): no shared header defines it;
//   the size comes from the HEAD row's element model, and the grade proves the layout the member needs.
// CRetailVector_pod8::erase(_pod8*, _pod8*) -- move the tail down with the inlined SGI counted copy, set `last`, return the first iterator
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0081C080, oracle length 59 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  mov eax,[f] ; push esi ; mov esi,[ecx+4] ; push edi ; mov edi,[l] ; sub esi,edi ; sar esi,3 ; test esi,esi ; mov edx,eax ; jle E ; sub edi,eax ; push ebx ; L: (copy 8 bytes from [edi+edx] to [edx]) ; add edx,0x8 ; dec esi ; jne L ; pop ebx ; E: pop edi ; mov [ecx+4],edx ; pop esi ; ret 8
// Retail vector erase for 8-byte trivially-copyable elements: `last = copy(l, last, f)` with the
// SGI counted `__copy` inlined (the compiler folds the source pointer into an offset from the
// destination), then the first iterator is returned. One of 12 bodies of this shape.
#include "stlport/fable_containers.h"
class CSkeletalMorphs { public: class CEntry { public: unsigned char _body[0x8]; }; };

// Explicit instantiation of the shared-header template: emits the pick-any COMDAT retail 0x0081C080 is.
template CSkeletalMorphs::CEntry* std::vector<CSkeletalMorphs::CEntry, std::allocator<CSkeletalMorphs::CEntry> >::erase(CSkeletalMorphs::CEntry*, CSkeletalMorphs::CEntry*);
