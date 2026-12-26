// CAIStateGroup_FireflyWander::Alloc() -- the AI state-group factory: new CAIStateGroup_FireflyWander (operator new 0x00BFEA1A, 0x34 bytes) with its compiler-generated default constructor inlined: CAIStateGroup_FlyingThingBase::CAIStateGroup_FlyingThingBase 0x009126C0 (out of line), then the CAIStateGroup_FireflyWander vftable 0x01289578
// Leaf: ?Alloc@CAIStateGroup_FireflyWander@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x008FF80E, 36 bytes (/Os: push esi ; push 0x34 ; call operator new ; mov esi,eax ; test esi,esi ; pop ecx ; je ; mov ecx,esi ;
//   call CAIStateGroup_FlyingThingBase::CAIStateGroup_FlyingThingBase ; mov dword ptr [esi],vftable ; mov eax,esi ; pop esi ; ret ; xor eax,eax ; pop esi ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_FireflyWander@@SIPAVCAIStateGroupBase@@XZ; push 0x34 = sizeof(CAIStateGroup_FireflyWander) (Ego_r.pdb); vftable 0x01289578 (RTTI .?AVCAIStateGroup_FireflyWander@@).
// Class (account C, 2026-12-26): engine/CAIStateGroup_FireflyWander.h. Rule R1: both PDBs mark the default constructor as compiler-generated, the class declares none, and this object writes the constructor 0x008FD804, the class table 0x01289578 and slot 0.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_FLYINGTHINGBASE_CTOR
#define FABLE_RETAIL_C3DVECTOR
#include "engine/CAIStateGroup_FireflyWander.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_FireflyWander::Alloc()
{
    return new CAIStateGroup_FireflyWander;
}
