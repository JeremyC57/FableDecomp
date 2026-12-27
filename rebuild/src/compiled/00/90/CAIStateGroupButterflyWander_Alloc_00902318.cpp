// CAIStateGroup_ButterflyWander::Alloc() -- the AI state-group factory: new CAIStateGroup_ButterflyWander (operator new 0x00BFEA1A, 0x30 bytes) with its compiler-generated default constructor inlined: CAIStateGroup_FlyingThingBase::CAIStateGroup_FlyingThingBase 0x009126C0 (out of line), then the CAIStateGroup_ButterflyWander vftable 0x0128B918
// Leaf: ?Alloc@CAIStateGroup_ButterflyWander@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00902318, 36 bytes (/Os: push esi ; push 0x30 ; call operator new ; mov esi,eax ; test esi,esi ; pop ecx ; je ; mov ecx,esi ;
//   call CAIStateGroup_FlyingThingBase::CAIStateGroup_FlyingThingBase ; mov dword ptr [esi],vftable ; mov eax,esi ; pop esi ; ret ; xor eax,eax ; pop esi ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_ButterflyWander@@SIPAVCAIStateGroupBase@@XZ; push 0x30 = sizeof(CAIStateGroup_ButterflyWander) (Ego_r.pdb); vftable 0x0128B918 (RTTI .?AVCAIStateGroup_ButterflyWander@@).
// Class (account C, 2026-12-26): engine/CAIStateGroup_ButterflyWander.h. Rule R1: both PDBs mark the default constructor as compiler-generated, the class declares none, and this object writes the constructor 0x008FF7E0, the class table 0x0128B918 and slot 0.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_FLYINGTHINGBASE_CTOR
#define FABLE_RETAIL_C3DVECTOR
#include "engine/CAIStateGroup_ButterflyWander.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_ButterflyWander::Alloc()
{
    return new CAIStateGroup_ButterflyWander;
}
