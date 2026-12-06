// CAIStateGroup_MinionSitAtHome::Alloc() -- the AI state-group factory: new CAIStateGroup_MinionSitAtHome (operator new 0x00BFEA1A, 0x40 bytes) with its compiler-generated default constructor inlined: CAIStateGroup_MinionSitOnSeatBase::CAIStateGroup_MinionSitOnSeatBase 0x008FF247 (out of line), then the CAIStateGroup_MinionSitAtHome vftable 0x0128B6C4
// Leaf: ?Alloc@CAIStateGroup_MinionSitAtHome@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x009021F9, 36 bytes (/Os: push esi ; push 0x40 ; call operator new ; mov esi,eax ; test esi,esi ; pop ecx ; je ; mov ecx,esi ;
//   call CAIStateGroup_MinionSitOnSeatBase::CAIStateGroup_MinionSitOnSeatBase ; mov dword ptr [esi],vftable ; mov eax,esi ; pop esi ; ret ; xor eax,eax ; pop esi ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_MinionSitAtHome@@SIPAVCAIStateGroupBase@@XZ; push 0x40 = sizeof(CAIStateGroup_MinionSitAtHome) (Ego_r.pdb); vftable 0x0128B6C4 (RTTI .?AVCAIStateGroup_MinionSitAtHome@@).
// BEST AFTER run rs1 (agent BEH9): slot 14 0x00938ED0 binds rs1's PDB spelling (MBE_NXZ) of the landed row.
// R1 (owner, 2026-12-06): Ego_r + FableWin mark CAIStateGroup_MinionSitAtHome's default ctor compiler-generated (R1_CTOR_FLAGS.tsv), so the class declares none and
//   `new CAIStateGroup_MinionSitAtHome` inlines the implicit one, as retail does. Layout: no engine header models CAIStateGroup_MinionSitAtHome, so it is declared here on engine/CAIStateGroup_MinionSitOnSeatBase.h (its base CAIStateGroup_MinionSitOnSeatBase; Ego_r.pdb sizeof 0x40: the base (0x3c) plus FrameToStopSitting +0x3c); virtuals: one per retail vftable slot bound to a CAIStateGroup_MinionSitAtHome spelling, with that spelling's access.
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
class CWorld; class CThingAICreature;
class CAIStateGroup_MinionSitAtHome : public CAIStateGroup_MinionSitOnSeatBase {
public:
    static CAIStateGroupBase* FABLE_FASTCALL Alloc();                   // 0x009021F9 Ego_r.pdb + FableWin.pdb
    virtual bool AllowPriorityOverlap();                                // slot 4 0x008FF36C ?AllowPriorityOverlap@CAIStateGroup_MinionSitAtHome@@UAE_NXZ, the landed row
protected:
    virtual void OnReplace();                                           // slot 10 0x00939220 ?OnReplace@CAIStateGroup_MinionSitAtHome@@MAEXXZ, the landed row
    virtual bool IsRunnable();                                          // slot 11 0x00939180 ?IsRunnable@CAIStateGroup_MinionSitAtHome@@MAE_NXZ, the landed row
    virtual void InitStateGroup(const CWorld&, CThingAICreature&);      // slot 13 0x00939130 ?InitStateGroup@CAIStateGroup_MinionSitAtHome@@MAEXABVCWorld@@AAVCThingAICreature@@@Z, the landed row
    virtual bool IsStateGroupStillValid() const;                        // slot 14 0x00938ED0 ?IsStateGroupStillValid@CAIStateGroup_MinionSitAtHome@@MBE_NXZ, run rs1's respelling of the landed row
    virtual bool GetPOwnerObject(class CThing **);                      // slot 16 0x00938EF0 ?GetPOwnerObject@CAIStateGroup_MinionSitAtHome@@MAE_NPAPAVCThing@@@Z, the landed row
    long FrameToStopSitting;                                            // +0x3c Ego_r.pdb
};
FABLE_STATIC_ASSERT(sizeof(CAIStateGroup_MinionSitAtHome) == 0x40);

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_MinionSitAtHome::Alloc()
{
    return new CAIStateGroup_MinionSitAtHome;
}