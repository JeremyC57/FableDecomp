// CAIStateGroup_BirdStartled::Alloc() -- the AI state-group factory: new CAIStateGroup_BirdStartled (operator new 0x00BFEA1A, 0x24 bytes) with its compiler-generated default constructor inlined: CAIStateGroup_FlyingThingBase::CAIStateGroup_FlyingThingBase 0x009126C0 (out of line), then the CAIStateGroup_BirdStartled vftable 0x012896C0
// Leaf: ?Alloc@CAIStateGroup_BirdStartled@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x008FF90E, 36 bytes (/Os: push esi ; push 0x24 ; call operator new ; mov esi,eax ; test esi,esi ; pop ecx ; je ; mov ecx,esi ;
//   call CAIStateGroup_FlyingThingBase::CAIStateGroup_FlyingThingBase ; mov dword ptr [esi],vftable ; mov eax,esi ; pop esi ; ret ; xor eax,eax ; pop esi ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_BirdStartled@@SIPAVCAIStateGroupBase@@XZ; push 0x24 = sizeof(CAIStateGroup_BirdStartled) (Ego_r.pdb); vftable 0x012896C0 (RTTI .?AVCAIStateGroup_BirdStartled@@).
// R1 (owner, 2026-12-06): Ego_r + FableWin mark CAIStateGroup_BirdStartled's default ctor compiler-generated (R1_CTOR_FLAGS.tsv), so the class declares none and
//   `new CAIStateGroup_BirdStartled` inlines the implicit one, as retail does. Layout: the shared header engine/CAIStateGroup_BirdStartled.h.
//   Base: CAIStateGroup_FlyingThingBase's default ctor is user-declared in Ego_r + FableWin (public), so FABLE_RETAIL_CAISTATEGROUP_FLYINGTHINGBASE_CTOR
//     declares it and the inlined implicit ctor calls the landed 0x009126C0 out of line.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_FLYINGTHINGBASE_CTOR
#define FABLE_RETAIL_CAISTATEGROUP_BIRDSTARTLED_ALLOC_DECLS
#include "engine/CAIStateGroup_BirdStartled.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_BirdStartled::Alloc()
{
    return new CAIStateGroup_BirdStartled;
}