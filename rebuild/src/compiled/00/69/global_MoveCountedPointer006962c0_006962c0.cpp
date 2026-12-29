// std::__copy(first, last, result, random_access_iterator_tag, int*) for CCountedPointer<NCreatureAction::CActionEventBase> -- copy-assign [first, last) onto result, return the advanced result
// Leaf: ??$__copy@PAV?$CCountedPointer@VCActionEventBase@NCreatureAction@@@@PAV1@H@std@@YIPAV?$CCountedPointer@VCActionEventBase@NCreatureAction@@@@PAV1@00ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006962C0, oracle length 115 bytes.
// Retail bytes:  push ecx ; push ebx ; mov ebx,ecx ; sub edx,ebx ; sar edx,3 ; test edx,edx ; jle Z ; push ebp ; push esi ; mov esi,[dest] ; push edi ; mov [esp+10h],edx ; L: mov edi,[ebx+4] ; mov eax,[esi+4] ; cmp eax,edi ; mov ebp,[ebx] ; je N ; test eax,eax ; je A ; dec dword ptr [eax] ; mov eax,[esi+4] ; cmp dword ptr [eax],0 ; jne A ; mov ecx,[eax+8] ; call [eax+4] ; mov eax,[esi+4] ; push eax ; call operator delete ; add esp,4 ; A: test edi,edi ; mov [esi],ebp ; mov [esi+4],edi ; je N ; inc dword ptr [edi] ; N: mov eax,[esp+10h] ; add ebx,8 ; add esi,8 ; dec eax ; mov [esp+10h],eax ; jne L ; mov eax,esi ; ... ret 0Ch ; Z: mov eax,[dest] ; ... ret 0Ch
// STLport's copy loop for random access iterators (`__fastcall`: first in ecx, last in edx, result and the two unused arguments on the stack, `ret 0Ch`): the signed
//   element count is counted down; each assignment is the inlined CCountedPointer::operator=: when the count blocks differ, release the block of the destination
//   (its delete function at +4 with the object in ecx, then operator delete 0x00BFE9BC at zero), take the object and the block of the source and count it.
// Element class: the call at 0x006940BE stands in CCreatureActionBase::FrameUpdate 0x00694020 and works on its vector ActionEvents (Ego_r.pdb: vector<CCountedPointer<NCreatureAction::CActionEventBase> >).
// Form: as row 0x00764BC0 (the same template function for another class), shared headers. Was the stand-in Move_CountedPointer_006962c0 with classes of its own.
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
namespace NCreatureAction { class CActionEventBase; }
typedef CCountedPointer<NCreatureAction::CActionEventBase> CActionEventPtr;
template CActionEventPtr* FABLE_FASTCALL std::__copy<CActionEventPtr*, CActionEventPtr*, int>(CActionEventPtr*, CActionEventPtr*, CActionEventPtr*, const std::random_access_iterator_tag&, int*);
