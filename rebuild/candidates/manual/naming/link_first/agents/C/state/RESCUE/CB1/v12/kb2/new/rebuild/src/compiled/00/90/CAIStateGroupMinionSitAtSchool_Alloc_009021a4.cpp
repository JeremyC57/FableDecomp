// CAIStateGroup_MinionSitAtSchool::Alloc() -- the AI state-group factory: new CAIStateGroup_MinionSitAtSchool (operator new 0x00BFEA1A, 0x3C bytes) with its compiler-generated default constructor inlined: CAIStateGroup_MinionSitOnSeatBase::CAIStateGroup_MinionSitOnSeatBase 0x008FF247 (out of line), then the CAIStateGroup_MinionSitAtSchool vftable 0x0128B674
// Leaf: ?Alloc@CAIStateGroup_MinionSitAtSchool@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x009021A4, 36 bytes (/Os: push esi ; push 0x3c ; call operator new ; mov esi,eax ; test esi,esi ; pop ecx ; je ; mov ecx,esi ;
//   call CAIStateGroup_MinionSitOnSeatBase::CAIStateGroup_MinionSitOnSeatBase ; mov dword ptr [esi],vftable ; mov eax,esi ; pop esi ; ret ; xor eax,eax ; pop esi ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_MinionSitAtSchool@@SIPAVCAIStateGroupBase@@XZ; push 0x3c = sizeof(CAIStateGroup_MinionSitAtSchool) (Ego_r.pdb); vftable 0x0128B674 (RTTI .?AVCAIStateGroup_MinionSitAtSchool@@).
// R1 (owner, 2026-12-06): Ego_r + FableWin mark CAIStateGroup_MinionSitAtSchool's default ctor compiler-generated (R1_CTOR_FLAGS.tsv), so the class declares none and
//   `new CAIStateGroup_MinionSitAtSchool` inlines the implicit one, as retail does. Layout: no engine header models CAIStateGroup_MinionSitAtSchool, so it is declared here on engine/CAIStateGroup_MinionSitOnSeatBase.h (its base CAIStateGroup_MinionSitOnSeatBase; Ego_r.pdb sizeof 0x3c = the base's, no own members); virtuals: one per retail vftable slot bound to a CAIStateGroup_MinionSitAtSchool spelling, with that spelling's access.
//   Base chain: CAIStateGroup_MinionSitOnSeatBase on CAIStateGroup_UsesSeat (user-declared protected ctor 0x008FF1F8, Ego_r + FableWin). The base's
//     ctor is compiler-generated in Ego_r + FableWin; its VIRTUAL_MODEL branch (retail slot order 14-18, with UsesSeat's _VIRTUALS_PASS27 slot 14)
//     gets a real CIntelligentPointer<CThing> POwner (+0x34) from _REAL_POWNER, so cl keeps that ctor out of line as retail does (0x008FF247).
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_USESSEAT_VIRTUALS_PASS27
#define FABLE_RETAIL_CAISTATEGROUP_MINIONSITONSEATBASE_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_MINIONSITONSEATBASE_REAL_POWNER
#include <stddef.h>
#include "fable_compiler.h"
#include "engine/CAIStateGroup_MinionSitOnSeatBase.h"
class CAIStateGroup_MinionSitAtSchool : public CAIStateGroup_MinionSitOnSeatBase {
public:
    static CAIStateGroupBase* FABLE_FASTCALL Alloc();                   // 0x009021A4 Ego_r.pdb + FableWin.pdb
protected:
    virtual bool InitCreaturePosition();                                // slot 3 0x0090FC50 ?InitCreaturePosition@CAIStateGroup_MinionSitAtSchool@@MAE_NXZ, the landed row
    virtual bool IsRunnable();                                          // slot 11 0x0090FD20 ?IsRunnable@CAIStateGroup_MinionSitAtSchool@@MAE_NXZ, the landed row
    virtual void Update();                                              // slot 12 0x0090FDB0 ?Update@CAIStateGroup_MinionSitAtSchool@@MAEXXZ, the landed row
    virtual bool IsStateGroupStillValid() const;                        // slot 14 0x0090FCD0 ?IsStateGroupStillValid@CAIStateGroup_MinionSitAtSchool@@MBE_NXZ, the landed row
    virtual class NCreatureMode::CModeSitBase * AllocChairSittingMode() const;// slot 15 0x0090F7D0 ?AllocChairSittingMode@CAIStateGroup_MinionSitAtSchool@@MBEPAVCModeSitBase@NCreatureMode@@XZ, the landed row
    virtual bool GetPOwnerObject(class CThing **);                      // slot 16 0x0090F7A0 ?GetPOwnerObject@CAIStateGroup_MinionSitAtSchool@@MAE_NPAPAVCThing@@@Z, the landed row
};
FABLE_STATIC_ASSERT(sizeof(CAIStateGroup_MinionSitAtSchool) == 0x3c);

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_MinionSitAtSchool::Alloc()
{
    return new CAIStateGroup_MinionSitAtSchool;
}