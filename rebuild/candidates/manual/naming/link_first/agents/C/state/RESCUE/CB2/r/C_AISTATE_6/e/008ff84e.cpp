// CAIStateGroup_SmallBirdWander::Alloc() -- the AI state-group factory: new CAIStateGroup_SmallBirdWander (operator new 0x00BFEA1A, 0x24 bytes) with its compiler-generated default constructor inlined: CAIStateGroup_FlyingThingBase::CAIStateGroup_FlyingThingBase 0x009126C0 (out of line), then the CAIStateGroup_SmallBirdWander vftable 0x012895CC
// Leaf: ?Alloc@CAIStateGroup_SmallBirdWander@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x008FF84E, 36 bytes (/Os: push esi ; push 0x24 ; call operator new ; mov esi,eax ; test esi,esi ; pop ecx ; je ; mov ecx,esi ;
//   call CAIStateGroup_FlyingThingBase::CAIStateGroup_FlyingThingBase ; mov dword ptr [esi],vftable ; mov eax,esi ; pop esi ; ret ; xor eax,eax ; pop esi ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_SmallBirdWander@@SIPAVCAIStateGroupBase@@XZ; push 0x24 = sizeof(CAIStateGroup_SmallBirdWander) (Ego_r.pdb); vftable 0x012895CC (RTTI .?AVCAIStateGroup_SmallBirdWander@@).
// Class (account C, 2026-12-26): engine/CAIStateGroup_SmallBirdWander.h. Rule R1: both PDBs mark the default constructor as compiler-generated, the class declares none, and this object writes the constructor 0x008FD829, the class table 0x012895CC and slot 0.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_FLYINGTHINGBASE_CTOR
#include "engine/CAIStateGroup_SmallBirdWander.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_SmallBirdWander::Alloc()
{
    return new CAIStateGroup_SmallBirdWander;
}
