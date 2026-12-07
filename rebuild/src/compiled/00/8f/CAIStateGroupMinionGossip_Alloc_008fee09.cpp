// CAIStateGroup_MinionGossip::Alloc() -- the AI state-group factory: new CAIStateGroup_MinionGossip (operator new 0x00BFEA1A, 0x24 bytes) with its compiler-generated default constructor inlined: CAIStateGroupBase::CAIStateGroupBase 0x008FD255, then the CAIStateGroup_MinionGossip vftable 0x01288E34
// Leaf: ?Alloc@CAIStateGroup_MinionGossip@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x008FEE09, 36 bytes (/Os: push esi ; push 0x24 ; call operator new ; mov esi,eax ; test esi,esi ; pop ecx ; je ; mov ecx,esi ;
//   call CAIStateGroupBase::CAIStateGroupBase ; mov dword ptr [esi],vftable ; mov eax,esi ; pop esi ; ret ; xor eax,eax ; pop esi ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_MinionGossip@@SIPAVCAIStateGroupBase@@XZ; push 0x24 = sizeof(CAIStateGroup_MinionGossip) (Ego_r.pdb, header assert); vftable 0x01288E34 (RTTI .?AVCAIStateGroup_MinionGossip@@).
// R1 (owner, 2026-12-06): Ego_r + FableWin mark CAIStateGroup_MinionGossip's default ctor compiler-generated (R1_CTOR_FLAGS.tsv), so the header declares none and
//   `new CAIStateGroup_MinionGossip` inlines the implicit one, as retail does. Preamble: the landed includer CAIStateGroupMinionGossip_UseLineOfSight_008fd3d9.cpp, minimised (each dropped line leaves the preprocessed class unchanged).
#define FABLE_RETAIL_CAISTATEGROUP_MINIONGOSSIP_R1_IMPLICIT_CTOR
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_GOSSIP
#include "engine/CAIStateGroup_MinionGossip.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_MinionGossip::Alloc()
{
    return new CAIStateGroup_MinionGossip;
}