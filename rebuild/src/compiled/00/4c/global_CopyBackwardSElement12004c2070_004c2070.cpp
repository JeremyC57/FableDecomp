// Leaf: ??$__copy_backward@PAVCMeshInfo@NGraphicAppearance@@PAV12@H@std@@YIPAVCMeshInfo@NGraphicAppearance@@PAV12@00ABUrandom_access_iterator_tag@0@PAH@Z
// SGI __copy_backward<SElement12*> (12-byte elements) -- counted backward copy, returns the moved-back result
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004C2070, oracle length 76 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; mov esi,edx ; sub edx,ecx ; (divide by 12) ; test eax,eax ; jle Z ; push ebx ; mov ecx,eax ; mov eax,[result] ; push edi ; L: sub esi,0xc ; sub eax,0xc ; dec ecx ; (block copy of 12 bytes from [esi] to [eax]) ; jne L ; pop edi ; pop ebx ; pop esi ; ret 0Ch ; Z: mov eax,[result] ; pop esi ; ret 0Ch
// SGI-STL `__copy_backward(first, last, result, random_access_iterator_tag, Distance*)` for
// 12-byte elements: `for (n = last - first; n > 0; --n) *--result = *--last;` and the moved-back
// result is returned. /Gr TU (__fastcall: first in ecx, last in edx, result + two tags on the
// stack, `ret 0Ch`). The POD copy is a block move through pointer registers. The manifest
// label (`_Move_backward` / `_Copy_backward`) is propagated from Dinkumware. One of 9 bodies.
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_PASS22_COPY_BACKWARD_FASTCALL
#include "engine/NGraphicAppearance_CMeshInfo.h"
#include "stlport/fable_containers.h"
using NGraphicAppearance::CMeshInfo;
namespace std {
template CMeshInfo* __fastcall __copy_backward<CMeshInfo*, CMeshInfo*, int>(CMeshInfo*, CMeshInfo*, CMeshInfo*, const random_access_iterator_tag&, int*);
}
