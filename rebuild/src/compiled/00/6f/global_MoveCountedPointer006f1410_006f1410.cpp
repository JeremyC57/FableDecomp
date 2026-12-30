// std::__copy over CCountedPointer<CCombatSequenceBase> -- copy-assign [first, last) onto dest (count-block release/adopt inlined), return the advanced dest
// Leaf: ??$__copy@PAV?$CCountedPointer@VCCombatSequenceBase@@@@PAV1@H@std@@YIPAV?$CCountedPointer@VCCombatSequenceBase@@@@PAV1@00ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006F1410, oracle length 115 bytes.
// Retail bytes:  push ecx ; push ebx ; mov ebx,ecx ; sub edx,ebx ; sar edx,3 ; test edx,edx ; jle Z ; push ebp ; push esi ; mov esi,[dest] ; push edi ; mov [esp+10h],edx ; L: mov edi,[ebx+4] ; mov eax,[esi+4] ; cmp eax,edi ; mov ebp,[ebx] ; je N ; test eax,eax ; je A ; dec dword ptr [eax] ; mov eax,[esi+4] ; cmp dword ptr [eax],0 ; jne A ; mov ecx,[eax+8] ; call [eax+4] ; mov eax,[esi+4] ; push eax ; call operator delete ; add esp,4 ; A: test edi,edi ; mov [esi],ebp ; mov [esi+4],edi ; je N ; inc dword ptr [edi] ; N: mov eax,[esp+10h] ; add ebx,8 ; add esi,8 ; dec eax ; mov [esp+10h],eax ; jne L ; mov eax,esi ; ... ret 0Ch ; Z: mov eax,[dest] ; ... ret 0Ch
// Retail std::copy back end for CCountedPointer elements (`__fastcall`: first in ecx, last in edx, dest and two empty tag arguments on the stack).
// Form: as row 0x00B82EC0 (the same template function, other types), shared headers.
#define FABLE_RETAIL_STLP_VECTOR
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
class CCombatSequenceBase;

template CCountedPointer<CCombatSequenceBase> * FABLE_FASTCALL std::__copy<CCountedPointer<CCombatSequenceBase> *, CCountedPointer<CCombatSequenceBase> *, int>(CCountedPointer<CCombatSequenceBase> *, CCountedPointer<CCombatSequenceBase> *, CCountedPointer<CCombatSequenceBase> *, std::random_access_iterator_tag const &, int *);
