// CAIStateGroup_KrakenTentacleAttack::Alloc() -- the AI state-group factory: new CAIStateGroup_KrakenTentacleAttack (operator new 0x00BFEA1A, 0x14 bytes) with its compiler-generated default constructor inlined: CAIStateGroupBase::CAIStateGroupBase 0x008FD255, then the CAIStateGroup_KrakenTentacleAttack vftable 0x128ABF4
// Leaf: ?Alloc@CAIStateGroup_KrakenTentacleAttack@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00901B93, 36 bytes (/Os: push esi ; push 0x14 ; call operator new ; mov esi,eax ; test esi,esi ; pop ecx ; je ; mov ecx,esi ;
//   call CAIStateGroupBase::CAIStateGroupBase ; mov dword ptr [esi],vftable ; mov eax,esi ; pop esi ; ret ; xor eax,eax ; pop esi ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_KrakenTentacleAttack@@SIPAVCAIStateGroupBase@@XZ; push 0x14 = sizeof(CAIStateGroup_KrakenTentacleAttack) (Ego_r.pdb 20 bytes); vftable 0x128ABF4 (RTTI .?AVCAIStateGroup_KrakenTentacleAttack@@ : CAIStateGroupBase).
// R1 (owner, 2026-12-06): Ego_r + FableWin mark CAIStateGroup_KrakenTentacleAttack's default ctor compiler-generated (R1_CTOR_FLAGS.tsv), so the class declares none and
//   `new CAIStateGroup_KrakenTentacleAttack` inlines the implicit one, as retail does.
// Layout: no engine header models CAIStateGroup_KrakenTentacleAttack, so it is declared here (the no-header form of the landed b14 rows) on engine/CAIStateGroupBase.h
//   (its polymorphic FABLE_RETAIL_CAISTATEGROUPBASE branch + _MEMBERS, sizeof 0x14); no own members (Ego_r.pdb sizeof = the base's).
//   Virtuals: the slots where retail vftable 0x128ABF4 differs from the base's 0x01288C60, each with the base slot's signature and the
//   access of the spelling bound at that slot. Nothing else is declared.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#include <stddef.h>
#include "fable_compiler.h"
#include "engine/CAIStateGroupBase.h"
#pragma pack(push, 1)
class CAIStateGroup_KrakenTentacleAttack : public CAIStateGroupBase {
public:
    static CAIStateGroupBase* FABLE_FASTCALL Alloc();                   // 0x00901B93 Ego_r.pdb + FableWin.pdb
protected:
    virtual bool IsRunnable();                                          // slot 11 0x009244D0 Ego_r.pdb + FableWin.pdb, the landed row 0x009244D0 ?IsRunnable@CAIStateGroup_KrakenTentacleAttack@@MAE_NXZ
    virtual void Update();                                              // slot 12 0x009251E0 Ego_r.pdb + FableWin.pdb, the landed row 0x009251E0 ?Update@CAIStateGroup_KrakenTentacleAttack@@MAEXXZ
};
#pragma pack(pop)
FABLE_STATIC_ASSERT(sizeof(CAIStateGroup_KrakenTentacleAttack) == 0x14);

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_KrakenTentacleAttack::Alloc()
{
    return new CAIStateGroup_KrakenTentacleAttack;
}