// CRetailVector_pod8::erase(_pod8*, _pod8*) -- move the tail down with the inlined SGI counted copy, set `last`, return the first iterator
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00515C20, oracle length 59 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  mov eax,[f] ; push esi ; mov esi,[ecx+4] ; push edi ; mov edi,[l] ; sub esi,edi ; sar esi,3 ; test esi,esi ; mov edx,eax ; jle E ; sub edi,eax ; push ebx ; L: (copy 8 bytes from [edi+edx] to [edx]) ; add edx,0x8 ; dec esi ; jne L ; pop ebx ; E: pop edi ; mov [ecx+4],edx ; pop esi ; ret 8
// Retail vector erase for 8-byte trivially-copyable elements: `last = copy(l, last, f)` with the
// SGI counted `__copy` inlined (the compiler folds the source pointer into an offset from the
// destination), then the first iterator is returned. One of 12 bodies of this shape.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00515c20 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?erase@?$vector@VC2DCoordI@@V?$allocator@VC2DCoordI@@@std@@@std@@QAEPAVC2DCoordI@@PAV3@0@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_STLP_VECTOR
#include "engine/C2DCoordI.h"
#include "stlport/fable_containers.h"

template C2DCoordI* std::vector<C2DCoordI>::erase(C2DCoordI*, C2DCoordI*);
