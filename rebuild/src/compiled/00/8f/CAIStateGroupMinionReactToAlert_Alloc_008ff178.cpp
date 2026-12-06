// CAIStateGroup_MinionReactToAlert::Alloc() -- the AI state-group factory: new CAIStateGroup_MinionReactToAlert (operator new 0x00BFEA1A, 0x1C bytes) with its compiler-generated default constructor inlined: CAIStateGroupBase::CAIStateGroupBase 0x008FD255, then the CAIStateGroup_MinionReactToAlert vftable 0x1289070
// Leaf: ?Alloc@CAIStateGroup_MinionReactToAlert@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x008FF178, 36 bytes (/Os: push esi ; push 0x1c ; call operator new ; mov esi,eax ; test esi,esi ; pop ecx ; je ; mov ecx,esi ;
//   call CAIStateGroupBase::CAIStateGroupBase ; mov dword ptr [esi],vftable ; mov eax,esi ; pop esi ; ret ; xor eax,eax ; pop esi ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_MinionReactToAlert@@SIPAVCAIStateGroupBase@@XZ; push 0x1c = sizeof(CAIStateGroup_MinionReactToAlert) (Ego_r.pdb 28 bytes); vftable 0x1289070 (RTTI .?AVCAIStateGroup_MinionReactToAlert@@ : CAIStateGroupBase).
// R1 (owner, 2026-12-06): Ego_r + FableWin mark CAIStateGroup_MinionReactToAlert's default ctor compiler-generated (R1_CTOR_FLAGS.tsv), so the class declares none and
//   `new CAIStateGroup_MinionReactToAlert` inlines the implicit one, as retail does.
// Layout: no engine header models CAIStateGroup_MinionReactToAlert, so it is declared here (the no-header form of the landed b14 rows) on engine/CAIStateGroupBase.h
//   (its polymorphic FABLE_RETAIL_CAISTATEGROUPBASE branch + _MEMBERS, sizeof 0x14); own members from Ego_r.pdb (ghidra_out/struct_layouts_egor.tsv) at the retail offsets, under pack(1), opaque `unsigned char X[N]` where the type is a class (real type in the comment; the inlined ctor constructs none of them).
//   Virtuals: the slots where retail vftable 0x1289070 differs from the base's 0x01288C60, each with the base slot's signature and the
//   access of the spelling bound at that slot. Nothing else is declared.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#include <stddef.h>
#include "fable_compiler.h"
#include "engine/CAIStateGroupBase.h"
#pragma pack(push, 1)
class CAIStateGroup_MinionReactToAlert : public CAIStateGroupBase {
public:
    static CAIStateGroupBase* FABLE_FASTCALL Alloc();                   // 0x008FF178 Ego_r.pdb + FableWin.pdb
    virtual void Initialise(CAIBrain& brain, CThingAICreature& creature, long priority, EScriptAIPriority scriptPriority, const CCharString& name);// slot 1  0x0090F0D0 Ego_r.pdb + FableWin.pdb, the landed row 0x0090F0D0 ?Initialise@CAIStateGroup_MinionReactToAlert@@UAEXAAVCAIBrain@@AAVCThingAICreature@@JW4EScriptAIPriority@@ABVCCharString@@@Z
    virtual bool IsRunnable();                                          // slot 11 0x0090F1B0 Ego_r.pdb + FableWin.pdb, the landed row 0x0090F1B0 ?IsRunnable@CAIStateGroup_MinionReactToAlert@@UAE_NXZ
    virtual void Update();                                              // slot 12 0x0090F1C0 Ego_r.pdb + FableWin.pdb, the landed row 0x0090F1C0 ?Update@CAIStateGroup_MinionReactToAlert@@UAEXXZ
public:
    unsigned long LastAlertReactedTo;                       // +0x14
    long Timer;                                             // +0x18
};
#pragma pack(pop)
FABLE_STATIC_ASSERT(sizeof(CAIStateGroup_MinionReactToAlert) == 0x1c);
FABLE_STATIC_ASSERT(offsetof(CAIStateGroup_MinionReactToAlert, LastAlertReactedTo) == 0x14);

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_MinionReactToAlert::Alloc()
{
    return new CAIStateGroup_MinionReactToAlert;
}