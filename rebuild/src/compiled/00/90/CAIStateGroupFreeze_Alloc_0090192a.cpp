// CAIStateGroup_Freeze::Alloc() -- the AI state-group factory: new CAIStateGroup_Freeze (operator new 0x00BFEA1A, 0x14 bytes) with its compiler-generated default constructor inlined: CAIStateGroupBase::CAIStateGroupBase 0x008FD255, then the CAIStateGroup_Freeze vftable 0x128A95C
// Leaf: ?Alloc@CAIStateGroup_Freeze@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x0090192A, 36 bytes (/Os: push esi ; push 0x14 ; call operator new ; mov esi,eax ; test esi,esi ; pop ecx ; je ; mov ecx,esi ;
//   call CAIStateGroupBase::CAIStateGroupBase ; mov dword ptr [esi],vftable ; mov eax,esi ; pop esi ; ret ; xor eax,eax ; pop esi ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_Freeze@@SIPAVCAIStateGroupBase@@XZ; push 0x14 = sizeof(CAIStateGroup_Freeze) (Ego_r.pdb 20 bytes); vftable 0x128A95C (RTTI .?AVCAIStateGroup_Freeze@@ : CAIStateGroupBase).
// R1 (owner, 2026-12-06): Ego_r + FableWin mark CAIStateGroup_Freeze's default ctor compiler-generated (R1_CTOR_FLAGS.tsv), so the class declares none and
//   `new CAIStateGroup_Freeze` inlines the implicit one, as retail does.
// Layout: no engine header models CAIStateGroup_Freeze, so it is declared here (the no-header form of the landed b14 rows) on engine/CAIStateGroupBase.h
//   (its polymorphic FABLE_RETAIL_CAISTATEGROUPBASE branch + _MEMBERS, sizeof 0x14); no own members (Ego_r.pdb sizeof = the base's).
//   Virtuals: the slots where retail vftable 0x128A95C differs from the base's 0x01288C60, each with the base slot's signature and the
//   access of the spelling bound at that slot. Nothing else is declared.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#include <stddef.h>
#include "fable_compiler.h"
#include "engine/CAIStateGroupBase.h"
#pragma pack(push, 1)
class CAIStateGroup_Freeze : public CAIStateGroupBase {
public:
    static CAIStateGroupBase* FABLE_FASTCALL Alloc();                   // 0x0090192A Ego_r.pdb + FableWin.pdb
    virtual bool IsRunnable();                                          // slot 11 0x009224E0 Ego_r.pdb + FableWin.pdb, the landed row 0x009224E0 ?IsRunnable@CAIStateGroup_Freeze@@UAE_NXZ
    virtual void Update();                                              // slot 12 0x009224F0 Ego_r.pdb + FableWin.pdb, the landed row 0x009224F0 ?Update@CAIStateGroup_Freeze@@UAEXXZ
};
#pragma pack(pop)
FABLE_STATIC_ASSERT(sizeof(CAIStateGroup_Freeze) == 0x14);

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_Freeze::Alloc()
{
    return new CAIStateGroup_Freeze;
}