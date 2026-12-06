// CAIStateGroup_SmallBirdWander::Alloc() -- the AI state-group factory: new CAIStateGroup_SmallBirdWander (operator new 0x00BFEA1A, 0x24 bytes) with its compiler-generated default constructor inlined: CAIStateGroup_FlyingThingBase::CAIStateGroup_FlyingThingBase 0x009126C0 (out of line), then the CAIStateGroup_SmallBirdWander vftable 0x012895CC
// Leaf: ?Alloc@CAIStateGroup_SmallBirdWander@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x008FF84E, 36 bytes (/Os: push esi ; push 0x24 ; call operator new ; mov esi,eax ; test esi,esi ; pop ecx ; je ; mov ecx,esi ;
//   call CAIStateGroup_FlyingThingBase::CAIStateGroup_FlyingThingBase ; mov dword ptr [esi],vftable ; mov eax,esi ; pop esi ; ret ; xor eax,eax ; pop esi ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_SmallBirdWander@@SIPAVCAIStateGroupBase@@XZ; push 0x24 = sizeof(CAIStateGroup_SmallBirdWander) (Ego_r.pdb); vftable 0x012895CC (RTTI .?AVCAIStateGroup_SmallBirdWander@@).
// R1 (owner, 2026-12-06): Ego_r + FableWin mark CAIStateGroup_SmallBirdWander's default ctor compiler-generated (R1_CTOR_FLAGS.tsv), so the class declares none and
//   `new CAIStateGroup_SmallBirdWander` inlines the implicit one, as retail does. Layout: no engine header models CAIStateGroup_SmallBirdWander, so it is declared here on engine/CAIStateGroup_FlyingThingBase.h (its base CAIStateGroup_FlyingThingBase; Ego_r.pdb sizeof 0x24 = the base's, no own members); virtuals: one per retail vftable slot bound to a CAIStateGroup_SmallBirdWander spelling, with that spelling's access.
//   Base: CAIStateGroup_FlyingThingBase's default ctor is user-declared in Ego_r + FableWin (public), so FABLE_RETAIL_CAISTATEGROUP_FLYINGTHINGBASE_CTOR
//     declares it and the inlined implicit ctor calls the landed 0x009126C0 out of line.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_FLYINGTHINGBASE_CTOR
#include <stddef.h>
#include "fable_compiler.h"
#include "engine/CAIStateGroup_FlyingThingBase.h"
class CAIStateGroup_SmallBirdWander : public CAIStateGroup_FlyingThingBase {
public:
    static CAIStateGroupBase* FABLE_FASTCALL Alloc();                   // 0x008FF84E Ego_r.pdb + FableWin.pdb
    virtual void Update();                                              // slot 12 0x00913EB0 Ego_r.pdb + FableWin.pdb ?Update@CAIStateGroup_SmallBirdWander@@UAEXXZ, the landed row 0x00913EB0
};
FABLE_STATIC_ASSERT(sizeof(CAIStateGroup_SmallBirdWander) == 0x24);

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_SmallBirdWander::Alloc()
{
    return new CAIStateGroup_SmallBirdWander;
}