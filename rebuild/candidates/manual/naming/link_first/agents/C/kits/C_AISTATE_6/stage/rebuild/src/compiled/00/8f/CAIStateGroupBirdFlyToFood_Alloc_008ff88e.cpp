// CAIStateGroup_BirdFlyToFood::Alloc() -- the AI state-group factory: new CAIStateGroup_BirdFlyToFood (operator new 0x00BFEA1A, 0x34 bytes) with its compiler-generated default constructor inlined: CAIStateGroup_FlyingThingBase::CAIStateGroup_FlyingThingBase 0x009126C0, then the CAIStateGroup_BirdFlyToFood vftable 0x0128961C
// Leaf: ?Alloc@CAIStateGroup_BirdFlyToFood@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x008FF88E, 36 bytes (/Os: push esi ; push 0x34 ; call operator new ; mov esi,eax ; test esi,esi ; pop ecx ; je ; mov ecx,esi ;
//   call CAIStateGroup_FlyingThingBase::CAIStateGroup_FlyingThingBase ; mov dword ptr [esi],vftable ; mov eax,esi ; pop esi ; ret ; xor eax,eax ; pop esi ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_BirdFlyToFood@@SIPAVCAIStateGroupBase@@XZ; push 0x34 = sizeof(CAIStateGroup_BirdFlyToFood) (Ego_r.pdb); vftable
//   0x0128961C (RTTI .?AVCAIStateGroup_BirdFlyToFood@@ : CAIStateGroup_FlyingThingBase).
// Class (account C, 2026-12-26): engine/CAIStateGroup_BirdFlyToFood.h. Rule R1: both PDBs mark the default constructor as compiler-generated, the class declares none, and this object writes the constructor 0x008FD84E, the class table 0x0128961C and slot 0.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_FLYINGTHINGBASE_CTOR
#define FABLE_RETAIL_C3DVECTOR
#include "engine/CAIStateGroup_BirdFlyToFood.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_BirdFlyToFood::Alloc()
{
    return new CAIStateGroup_BirdFlyToFood;
}
