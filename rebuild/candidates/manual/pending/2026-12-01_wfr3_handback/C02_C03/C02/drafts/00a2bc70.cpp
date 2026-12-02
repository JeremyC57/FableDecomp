// std::__copy<C3DAnimationInfo*, C3DAnimationInfo*, int>(first, last, result, random_access_iterator_tag, int*) -- counted forward copy
//   through C3DAnimationInfo::operator= @ 0x00A2B4E0 (40-byte elements), returns the advanced result
// Leaf: ??$__copy@PAVC3DAnimationInfo@@PAV1@H@std@@YIPAVC3DAnimationInfo@@PAV1@00ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A2BC70, oracle length 67 bytes, __fastcall (first in ecx, last in edx, result and the
//   two tags on the stack, `ret 0Ch`).
// Retail bytes:  push esi ; mov esi,ecx ; sub edx,esi ; (divide by 40) ; test eax,eax ; jle Z ; push ebx ; push edi ; mov edi,[result] ; mov ebx,eax ; L: push esi ; mov ecx,edi ; call C3DAnimationInfo::operator= ; add esi,0x28 ; add edi,0x28 ; dec ebx ; jne L ; mov eax,edi ; pop edi ; pop ebx ; pop esi ; ret 0Ch ; Z: mov eax,[result] ; pop esi ; ret 0Ch
// wfr3 C02 (u5): was the stand-in free function ?Copy_CElement40_00a2b4e0_00a2bc70@@... over a local 40-byte CElement40 with an
//   out-of-line operator=. Identity: the assignment 0x00A2B4E0 is Ego_r.pdb ??4C3DAnimationInfo@@QAEAAV0@ABV0@@Z (the landed 0x00A2B4E0
//   self, declared by engine/C3DAnimationInfo.h under FABLE_RETAIL_C3DANIMATIONINFO_BUILD), and this helper's std spelling is the one the
//   landed vector<C3DAnimationInfo>::erase 0x00A2CBD0 already binds (the tracker spelling of 0x00A2BC70). Shape: the header's STLport
//   _algobase.h random-access __copy, kept out of line (FABLE_RETAIL_STLP_COPY_NOINLINE), explicitly instantiated.
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_C3DANIMATIONINFO
#define FABLE_RETAIL_C3DANIMATIONINFO_BUILD
#include "engine/C3DAnimationInfo.h"
template C3DAnimationInfo* __fastcall std::__copy<C3DAnimationInfo*, C3DAnimationInfo*, int>(C3DAnimationInfo*, C3DAnimationInfo*, C3DAnimationInfo*, const std::random_access_iterator_tag&, int*);
