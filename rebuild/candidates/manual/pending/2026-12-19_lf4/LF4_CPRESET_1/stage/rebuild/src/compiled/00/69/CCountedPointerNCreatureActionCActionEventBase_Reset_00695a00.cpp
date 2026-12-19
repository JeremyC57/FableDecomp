// CCountedPointer<NCreatureAction::CActionEventBase>::Reset(T* data) -- drop the current share (destroying the pointee on the last reference), then adopt data with a fresh count block
// Leaf: ?Reset@?$CCountedPointer@VCActionEventBase@NCreatureAction@@@@QAEXPAVCActionEventBase@NCreatureAction@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00695A00, oracle length 103 bytes, thiscall `ret 4`.
// Retail bytes:  push esi ; mov esi,ecx ; mov eax,[esi+4] ; test eax,eax ; je A ; dec dword ptr [eax] ; mov eax,[esi+4] ; cmp dword ptr [eax],0 ; jne A ; mov ecx,[eax+8] ; call [eax+4] ; mov eax,[esi+4] ; push eax ; call operator delete ; add esp,4 ; A: mov eax,[esp+8] ; test eax,eax ; mov dword ptr [esi+4],0 ; mov [esi],eax ; je Z ; push 0Ch ; call operator new ; add esp,4 ; test eax,eax ; je N ; mov ecx,[esi] ; mov dword ptr [eax],1 ; mov dword ptr [eax+4],offset Destroy ; mov [eax+8],ecx ; mov [esi+4],eax ; pop esi ; ret 4 ; N: xor eax,eax ; mov [esi+4],eax ; Z: pop esi ; ret 4
// Name (LF4 link-first, 2026-12-19): FableWin.pdb 0x01DBB980 ?Reset@?$CCountedPointer@VCActionEventBase@NCreatureAction@@@@QAEXPAVCActionEventBase@NCreatureAction@@@Z; the landed callers bind 0x00695A00 under it
//   (link probe wrong binding: they bound the pick-any copy in 0x006946C0, CCreatureActionBase::InitialiseActionEvents). Was a local count-block stand-in class view.
// Form: an explicit instantiation of the shared engine/CCountedPointer.h Reset (the default body, as the landed copy rows emit it), pick-any
//   like every other instance of the template; the copy in 0x006946C0 is comdat_cmp IDENTICAL (bytes, operator new / delete and DeleteData relocations).
//   FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY leaves the stored deleter ?DeleteData@ (its own row) an external; T is only declared.
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY
#include "engine/CCountedPointer.h"
namespace NCreatureAction { class CActionEventBase; }

template void CCountedPointer<NCreatureAction::CActionEventBase>::Reset(NCreatureAction::CActionEventBase* data);
