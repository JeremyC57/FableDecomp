// CAIStateGroup_BirdFlyToFood::Alloc() -- the AI state-group factory: new CAIStateGroup_BirdFlyToFood (operator new 0x00BFEA1A, 0x34 bytes) with its compiler-generated default constructor inlined: CAIStateGroup_FlyingThingBase::CAIStateGroup_FlyingThingBase 0x009126C0, then the CAIStateGroup_BirdFlyToFood vftable 0x0128961C
// Leaf: ?Alloc@CAIStateGroup_BirdFlyToFood@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x008FF88E, 36 bytes (/Os: push esi ; push 0x34 ; call operator new ; mov esi,eax ; test esi,esi ; pop ecx ; je ; mov ecx,esi ;
//   call CAIStateGroup_FlyingThingBase::CAIStateGroup_FlyingThingBase ; mov dword ptr [esi],vftable ; mov eax,esi ; pop esi ; ret ; xor eax,eax ; pop esi ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_BirdFlyToFood@@SIPAVCAIStateGroupBase@@XZ; push 0x34 = sizeof(CAIStateGroup_BirdFlyToFood) (Ego_r.pdb); vftable
//   0x0128961C (RTTI .?AVCAIStateGroup_BirdFlyToFood@@ : CAIStateGroup_FlyingThingBase).
// R1 (owner, 2026-12-06): Ego_r + FableWin mark CAIStateGroup_BirdFlyToFood's default ctor compiler-generated (R1_CTOR_FLAGS.tsv): no ctor declared, the implicit one inlines.
// The class has no engine header: declared here as the landed sibling SmallBirdWander::Alloc 0x008FF84E declares its class (CAIStateGroup_FlyingThingBase with
//   FABLE_RETAIL_CAISTATEGROUP_FLYINGTHINGBASE_CTOR), with its own overrides (Ego_r.pdb + FableWin.pdb, public virtual): slot 1 Initialise 0x008FD860, slot 11
//   IsRunnable 0x00913F30, slot 12 Update 0x00913F00; members FoodPos +0x24, FrameLastFoundFood +0x30 (Ego_r.pdb).
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_FLYINGTHINGBASE_CTOR
#include <stddef.h>
#include "fable_compiler.h"
#include "engine/CAIStateGroup_FlyingThingBase.h"
#include "engine/C3DVector.h"
class CAIStateGroup_BirdFlyToFood : public CAIStateGroup_FlyingThingBase {
public:
    static CAIStateGroupBase* FABLE_FASTCALL Alloc();                   // 0x008FF88E Ego_r.pdb + FableWin.pdb
    virtual void Initialise(CAIBrain& brain, CThingAICreature& creature, long priority, EScriptAIPriority scriptPriority,
                            const CCharString& name);                   // slot 1 0x008FD860
    virtual bool IsRunnable();                                          // slot 11 0x00913F30
    virtual void Update();                                              // slot 12 0x00913F00
    C3DVector     FoodPos;                                              // +0x24
    unsigned long FrameLastFoundFood;                                   // +0x30
};
FABLE_STATIC_ASSERT(sizeof(CAIStateGroup_BirdFlyToFood) == 0x34);
CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_BirdFlyToFood::Alloc()
{
    return new CAIStateGroup_BirdFlyToFood;
}