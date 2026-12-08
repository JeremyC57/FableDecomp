// CAIStateGroup_MinionLeaveRegion::Alloc() -- the AI state-group factory: new CAIStateGroup_MinionLeaveRegion (operator new 0x00BFEA1A, 0x20 bytes) with its compiler-generated default constructor inlined: CAIStateGroupBase::CAIStateGroupBase 0x008FD255, then the CAIStateGroup_MinionLeaveRegion vftable 0x0128A380
// Leaf: ?Alloc@CAIStateGroup_MinionLeaveRegion@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00900D9E, 36 bytes (/Os: push esi ; push 0x20 ; call operator new ; mov esi,eax ; test esi,esi ; pop ecx ; je ; mov ecx,esi ;
//   call CAIStateGroupBase::CAIStateGroupBase ; mov dword ptr [esi],vftable ; mov eax,esi ; pop esi ; ret ; xor eax,eax ; pop esi ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_MinionLeaveRegion@@SIPAVCAIStateGroupBase@@XZ; push 0x20 = sizeof(CAIStateGroup_MinionLeaveRegion) (Ego_r.pdb,
//   header assert); vftable 0x0128A380 (RTTI .?AVCAIStateGroup_MinionLeaveRegion@@), whose slot 12 is 0x0091E4B0 ?Update@CAIStateGroup_MinionLeaveRegion@@MAEXXZ
//   (run uMR's respell, agent BEH65: lands first).
// R1 (owner, 2026-12-06): Ego_r + FableWin mark the class's default ctor compiler-generated (batches/2026-12-06_landing_beh2/R1_CTOR_FLAGS.tsv line 00900d9e:
//   "public compiler-generated ()" in both; the nS2 AvoidRegionExit 0x00901E45 form): the header declares none and
//   `new CAIStateGroup_MinionLeaveRegion` inlines the implicit one, as retail does. Header: FABLE_RETAIL_CAISTATEGROUP_MINIONLEAVEREGION_VIRTUAL_MODEL plus
//   FABLE_RETAIL_CAISTATEGROUP_GETNAME_ALLOC for the Alloc declaration (existing opt-ins).
#define FABLE_RETAIL_CAISTATEGROUP_MINIONLEAVEREGION_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_GETNAME_ALLOC
#include "engine/CAIStateGroup_MinionLeaveRegion.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_MinionLeaveRegion::Alloc()
{
    return new CAIStateGroup_MinionLeaveRegion;
}