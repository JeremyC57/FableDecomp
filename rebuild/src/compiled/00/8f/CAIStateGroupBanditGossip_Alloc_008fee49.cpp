// CAIStateGroup_BanditGossip::Alloc() -- the AI state-group factory: new CAIStateGroup_BanditGossip (operator new 0x00BFEA1A, 0x28 bytes) with its compiler-generated default constructor inlined: CAIStateGroupBase::CAIStateGroupBase 0x008FD255, then the CAIStateGroup_BanditGossip vftable 0x01288E94
// Leaf: ?Alloc@CAIStateGroup_BanditGossip@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x008FEE49, 36 bytes (/Os: push esi ; push 0x28 ; call operator new ; mov esi,eax ; test esi,esi ; pop ecx ; je ; mov ecx,esi ;
//   call CAIStateGroupBase::CAIStateGroupBase ; mov dword ptr [esi],vftable ; mov eax,esi ; pop esi ; ret ; xor eax,eax ; pop esi ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_BanditGossip@@SIPAVCAIStateGroupBase@@XZ; push 0x28 = sizeof(CAIStateGroup_BanditGossip) (Ego_r.pdb, header assert); vftable 0x01288E94 (RTTI .?AVCAIStateGroup_BanditGossip@@).
// R1 (owner, 2026-12-06): Ego_r + FableWin mark CAIStateGroup_BanditGossip's default ctor compiler-generated (R1_CTOR_FLAGS.tsv), so the header declares none and
//   `new CAIStateGroup_BanditGossip` inlines the implicit one, as retail does; the base CAIStateGroup_MinionGossip ctor is compiler-generated too (both PDBs), so it inlines as well. Preamble: the landed includer CAIStateGroupBanditGossip_UseLineOfSight_008fd40a.cpp, minimised (each dropped line leaves the preprocessed class unchanged).
#define FABLE_RETAIL_CAISTATEGROUP_BANDITGOSSIP_R1_IMPLICIT_CTOR
#define FABLE_RETAIL_CAISTATEGROUP_MINIONGOSSIP_R1_IMPLICIT_CTOR
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_GOSSIP
#include "engine/CAIStateGroup_BanditGossip.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_BanditGossip::Alloc()
{
    return new CAIStateGroup_BanditGossip;
}