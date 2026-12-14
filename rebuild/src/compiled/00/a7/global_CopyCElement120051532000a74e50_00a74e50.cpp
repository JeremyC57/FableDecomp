// SGI __copy<CElement12_00515320*> (random-access, 12-byte elements assigned through operator= @ 0x00515320) -- counted forward copy, returns the advanced result
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A74E50, oracle length 66 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; mov esi,ecx ; sub edx,esi ; (divide by 12) ; test eax,eax ; jle Z ; push ebx ; push edi ; mov edi,[result] ; mov ebx,eax ; L: push esi ; mov ecx,edi ; call CElement12_00515320::operator= ; add esi,0xc ; add edi,0xc ; dec ebx ; jne L ; mov eax,edi ; pop edi ; pop ebx ; pop esi ; ret 0Ch ; Z: mov eax,[result] ; pop esi ; ret 0Ch
// SGI-STL `__copy(first, last, result, random_access_iterator_tag, Distance*)` for 12-byte
// elements with an out-of-line copy-assignment operator @ 0x00515320: the signed element count
// is computed once, each element is assigned (`*result = *first`) and the advanced result is
// returned. /Gr TU (__fastcall: first in ecx, last in edx, result + two tags on the stack).
// The manifest label (`_Copy_impl<...>`) is propagated from Dinkumware. One of 9 bodies.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00a74e50 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??$__copy@PAV?$CArray@VC2DLineF@@@@PAV1@H@std@@YIPAV?$CArray@VC2DLineF@@@@PAV1@00ABUrandom_access_iterator_tag@0@PAH@Z
// Flags: /O2 /Oy /W3 /Gr
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#include "engine/C2DLineF.h"
#include "engine/CArray.h"

typedef CArray<C2DLineF> Lines;
template Lines* __fastcall std::__copy(Lines*, Lines*, Lines*, const std::random_access_iterator_tag&, int*);
