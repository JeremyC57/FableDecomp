// Leaf: ?erase@?$vector@UCSubPatchSorterEntry@CEngineLandscapeRenderer@@V?$allocator@UCSubPatchSorterEntry@CEngineLandscapeRenderer@@@std@@@std@@QAEPAUCSubPatchSorterEntry@CEngineLandscapeRenderer@@PAU34@0@Z
// std::vector<CEngineLandscapeRenderer::CSubPatchSorterEntry>::erase(first, last) -- move the tail down with the inlined SGI counted copy, set the end, return the first iterator
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B6C0D0, oracle length 59 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  mov eax,[f] ; push esi ; mov esi,[ecx+4] ; push edi ; mov edi,[l] ; sub esi,edi ; sar esi,3 ; test esi,esi ; mov edx,eax ; jle E ; sub edi,eax ; push ebx ; L: (copy 8 bytes from [edi+edx] to [edx]) ; add edx,0x8 ; dec esi ; jne L ; pop ebx ; E: pop edi ; mov [ecx+4],edx ; pop esi ; ret 8
// Retail vector erase for 8-byte trivially-copyable elements: `last = copy(l, last, f)` with the
// SGI counted `__copy` inlined (the compiler folds the source pointer into an offset from the
// destination), then the first iterator is returned. One of 12 bodies of this shape.
// Element: Ego_r.pdb CEngineLandscapeRenderer::CSubPatchSorterEntry (8 bytes, engine/CEngineLandscapeRenderer.h), as in the caller resize 0x00B6CC90.
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER
#include "stlport/fable_containers.h"
#include "engine/CEngineLandscapeRenderer.h"

// Explicit instantiation of the shared header's template: emits the pick-any COMDAT retail 0x00B6C0D0 is.
template CEngineLandscapeRenderer::CSubPatchSorterEntry* std::vector<CEngineLandscapeRenderer::CSubPatchSorterEntry>::erase(CEngineLandscapeRenderer::CSubPatchSorterEntry*, CEngineLandscapeRenderer::CSubPatchSorterEntry*);
