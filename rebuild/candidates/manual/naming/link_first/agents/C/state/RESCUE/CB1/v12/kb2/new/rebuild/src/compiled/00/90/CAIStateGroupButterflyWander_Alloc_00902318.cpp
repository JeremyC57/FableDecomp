// CAIStateGroup_ButterflyWander::Alloc() -- the AI state-group factory: new CAIStateGroup_ButterflyWander (operator new 0x00BFEA1A, 0x30 bytes) with its compiler-generated default constructor inlined: CAIStateGroup_FlyingThingBase::CAIStateGroup_FlyingThingBase 0x009126C0 (out of line), then the CAIStateGroup_ButterflyWander vftable 0x0128B918
// Leaf: ?Alloc@CAIStateGroup_ButterflyWander@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00902318, 36 bytes (/Os: push esi ; push 0x30 ; call operator new ; mov esi,eax ; test esi,esi ; pop ecx ; je ; mov ecx,esi ;
//   call CAIStateGroup_FlyingThingBase::CAIStateGroup_FlyingThingBase ; mov dword ptr [esi],vftable ; mov eax,esi ; pop esi ; ret ; xor eax,eax ; pop esi ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_ButterflyWander@@SIPAVCAIStateGroupBase@@XZ; push 0x30 = sizeof(CAIStateGroup_ButterflyWander) (Ego_r.pdb); vftable 0x0128B918 (RTTI .?AVCAIStateGroup_ButterflyWander@@).
// R1 (owner, 2026-12-06): Ego_r + FableWin mark CAIStateGroup_ButterflyWander's default ctor compiler-generated, so the class declares none and `new CAIStateGroup_ButterflyWander` inlines the
//   implicit one, as retail does. Layout: no engine header models CAIStateGroup_ButterflyWander, so it is declared here on engine/CAIStateGroup_FlyingThingBase.h (the landed
//   SmallBirdWander 0x008FF84E form), with its Ego_r.pdb members at their offsets; virtuals: the retail vftable slots bound to CAIStateGroup_ButterflyWander spellings.
//   Base: CAIStateGroup_FlyingThingBase's default ctor is user-declared in Ego_r + FableWin (public), so FABLE_RETAIL_CAISTATEGROUP_FLYINGTHINGBASE_CTOR
//     declares it and the inlined implicit ctor calls the landed 0x009126C0 out of line.
// BEST AFTER run rs1 (agent BEH9): slot 12 0x0093D030 (and slot 1 0x0093CFE0 where rs1 respelt it) bind rs1's PDB spellings of the landed rows.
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
class CAIStateGroup_ButterflyWander : public CAIStateGroup_FlyingThingBase {
public:
    static CAIStateGroupBase* FABLE_FASTCALL Alloc();                   // 0x00902318 Ego_r.pdb + FableWin.pdb
    virtual void Initialise(CAIBrain&, CThingAICreature&, long, EScriptAIPriority, const CCharString&); // slot 1 0x0093CFE0 Ego_r.pdb + FableWin.pdb ?Initialise@CAIStateGroup_ButterflyWander@@UAEXAAVCAIBrain@@AAVCThingAICreature@@JW4EScriptAIPriority@@ABVCCharString@@@Z
    virtual void Update();                                              // slot 12 0x0093D030 Ego_r.pdb + FableWin.pdb ?Update@CAIStateGroup_ButterflyWander@@UAEXXZ
protected:
    C3DVector StartPos;                                                 // +0x24 Ego_r.pdb
};
FABLE_STATIC_ASSERT(sizeof(CAIStateGroup_ButterflyWander) == 0x30);

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_ButterflyWander::Alloc()
{
    return new CAIStateGroup_ButterflyWander;
}