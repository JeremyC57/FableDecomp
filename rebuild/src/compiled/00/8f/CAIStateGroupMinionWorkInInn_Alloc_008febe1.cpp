// CAIStateGroup_MinionWorkInInn::Alloc() -- the AI state-group factory: new CAIStateGroup_MinionWorkInInn (operator new 0x00BFEA1A, 0x14 bytes) with its compiler-generated default constructor inlined: CAIStateGroupBase::CAIStateGroupBase 0x008FD255, then the CAIStateGroup_MinionWorkInInn vftable 0x01288CC8
// Leaf: ?Alloc@CAIStateGroup_MinionWorkInInn@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x008FEBE1, 36 bytes (/Os: push esi ; push 0x14 ; call operator new ; mov esi,eax ; test esi,esi ; pop ecx ; je ; mov ecx,esi ;
//   call CAIStateGroupBase::CAIStateGroupBase ; mov dword ptr [esi],vftable ; mov eax,esi ; pop esi ; ret ; xor eax,eax ; pop esi ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_MinionWorkInInn@@SIPAVCAIStateGroupBase@@XZ; push 0x14 = sizeof(CAIStateGroup_MinionWorkInInn) (Ego_r.pdb, header assert); vftable 0x01288CC8 (RTTI .?AVCAIStateGroup_MinionWorkInInn@@).
// R1 (owner, 2026-12-06): Ego_r + FableWin mark CAIStateGroup_MinionWorkInInn's default ctor compiler-generated (R1_CTOR_FLAGS.tsv), so the header declares none and
//   `new CAIStateGroup_MinionWorkInInn` inlines the implicit one, as retail does. Preamble: the landed includer CAIBrain_dynamicinitializerforStateGroupInfoobjectsymbolE_0121f86f.cpp, minimised (each dropped line leaves the preprocessed class unchanged).
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#include "engine/CAIStateGroup_MinionWorkInInn.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_MinionWorkInInn::Alloc()
{
    return new CAIStateGroup_MinionWorkInInn;
}