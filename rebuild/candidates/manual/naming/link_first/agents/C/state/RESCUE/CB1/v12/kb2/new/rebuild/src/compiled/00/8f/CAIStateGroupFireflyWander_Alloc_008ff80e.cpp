// CAIStateGroup_FireflyWander::Alloc() -- the AI state-group factory: new CAIStateGroup_FireflyWander (operator new 0x00BFEA1A, 0x34 bytes) with its compiler-generated default constructor inlined: CAIStateGroup_FlyingThingBase::CAIStateGroup_FlyingThingBase 0x009126C0 (out of line), then the CAIStateGroup_FireflyWander vftable 0x01289578
// Leaf: ?Alloc@CAIStateGroup_FireflyWander@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x008FF80E, 36 bytes (/Os: push esi ; push 0x34 ; call operator new ; mov esi,eax ; test esi,esi ; pop ecx ; je ; mov ecx,esi ;
//   call CAIStateGroup_FlyingThingBase::CAIStateGroup_FlyingThingBase ; mov dword ptr [esi],vftable ; mov eax,esi ; pop esi ; ret ; xor eax,eax ; pop esi ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_FireflyWander@@SIPAVCAIStateGroupBase@@XZ; push 0x34 = sizeof(CAIStateGroup_FireflyWander) (Ego_r.pdb); vftable 0x01289578 (RTTI .?AVCAIStateGroup_FireflyWander@@).
// R1 (owner, 2026-12-06): Ego_r + FableWin mark CAIStateGroup_FireflyWander's default ctor compiler-generated, so the class declares none and `new CAIStateGroup_FireflyWander` inlines the
//   implicit one, as retail does. Layout: no engine header models CAIStateGroup_FireflyWander, so it is declared here on engine/CAIStateGroup_FlyingThingBase.h (the landed
//   SmallBirdWander 0x008FF84E form), with its Ego_r.pdb members at their offsets; virtuals: the retail vftable slots bound to CAIStateGroup_FireflyWander spellings.
//   Base: CAIStateGroup_FlyingThingBase's default ctor is user-declared in Ego_r + FableWin (public), so FABLE_RETAIL_CAISTATEGROUP_FLYINGTHINGBASE_CTOR
//     declares it and the inlined implicit ctor calls the landed 0x009126C0 out of line.
// BEST AFTER run rs1 (agent BEH9): slot 12 0x00911F80 (and slot 1 0x00911F20 where rs1 respelt it) bind rs1's PDB spellings of the landed rows.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_FLYINGTHINGBASE_CTOR
#define FABLE_RETAIL_C3DVECTOR
#include <stddef.h>
#include "fable_compiler.h"
#include "engine/C3DVector.h"
#include "engine/CAIStateGroup_FlyingThingBase.h"
enum EScriptAIPriority;
class CAIBrain; class CThingAICreature; class CCharString;
class CAIStateGroup_FireflyWander : public CAIStateGroup_FlyingThingBase {
public:
    static CAIStateGroupBase* FABLE_FASTCALL Alloc();                   // 0x008FF80E Ego_r.pdb + FableWin.pdb
    virtual void Initialise(CAIBrain&, CThingAICreature&, long, EScriptAIPriority, const CCharString&); // slot 1 0x00911F20 Ego_r.pdb + FableWin.pdb ?Initialise@CAIStateGroup_FireflyWander@@UAEXAAVCAIBrain@@AAVCThingAICreature@@JW4EScriptAIPriority@@ABVCCharString@@@Z
    virtual void Update();                                              // slot 12 0x00911F80 Ego_r.pdb + FableWin.pdb ?Update@CAIStateGroup_FireflyWander@@UAEXXZ
protected:
    C3DVector StartPos;                                                 // +0x24 Ego_r.pdb
    unsigned long FrameLastChanged;                                     // +0x30 Ego_r.pdb
};
FABLE_STATIC_ASSERT(sizeof(CAIStateGroup_FireflyWander) == 0x34);

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_FireflyWander::Alloc()
{
    return new CAIStateGroup_FireflyWander;
}