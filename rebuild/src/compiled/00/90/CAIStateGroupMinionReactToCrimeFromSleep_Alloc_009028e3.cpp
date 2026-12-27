// CAIStateGroup_MinionReactToCrimeFromSleep::Alloc() -- the AI state-group factory: new CAIStateGroup_MinionReactToCrimeFromSleep (operator new 0x00BFEA1A, 0x24 bytes) with its compiler-generated default constructor inlined: CAIStateGroup_MinionReactToCrime::CAIStateGroup_MinionReactToCrime 0x00900B41 (out of line), then the CAIStateGroup_MinionReactToCrimeFromSleep vftable 0x0128C594
// Leaf: ?Alloc@CAIStateGroup_MinionReactToCrimeFromSleep@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x009028E3, 36 bytes (/Os: push esi ; push 0x24 ; call operator new ; mov esi,eax ; test esi,esi ; pop ecx ; je ; mov ecx,esi ;
//   call CAIStateGroup_MinionReactToCrime::CAIStateGroup_MinionReactToCrime ; mov dword ptr [esi],vftable ; mov eax,esi ; pop esi ; ret ; xor eax,eax ; pop esi ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_MinionReactToCrimeFromSleep@@SIPAVCAIStateGroupBase@@XZ; push 0x24 = sizeof(CAIStateGroup_MinionReactToCrimeFromSleep) (Ego_r.pdb); vftable 0x0128C594 (RTTI .?AVCAIStateGroup_MinionReactToCrimeFromSleep@@).
// R1 (owner, 2026-12-06): Ego_r + FableWin mark CAIStateGroup_MinionReactToCrimeFromSleep's default ctor compiler-generated (R1_CTOR_FLAGS.tsv), so the class declares none and
//   `new CAIStateGroup_MinionReactToCrimeFromSleep` inlines the implicit one, as retail does. Layout: no engine header models CAIStateGroup_MinionReactToCrimeFromSleep, so it is declared here on engine/CAIStateGroup_MinionReactToCrime.h (its base CAIStateGroup_MinionReactToCrime; Ego_r.pdb sizeof 0x24 = the base's, no own members); virtuals: one per retail vftable slot bound to a CAIStateGroup_MinionReactToCrimeFromSleep spelling, with that spelling's access.
//   Base: CAIStateGroup_MinionReactToCrime's default ctor is compiler-generated in Ego_r + FableWin; its retail branch (FABLE_RETAIL_CAISTATEGROUP_MINIONREACTTOCRIME)
//     constructs a real CIntelligentPointer<CThingBuilding> ForceOpenBuilding (+0x1B), so cl keeps the base ctor out of line as retail does (0x00900B41).
//   The branch declares that ctor unconditionally; _R1_IMPLICIT_CTOR (the accepted add-only R1 wrapper) drops the declaration, so the base
//   ctor is the implicit one, as both PDBs have it; _R1_IMPLICIT_DTOR likewise drops the declared virtual dtor (compiler-generated in both
//   PDBs), so the slot-0 ??_G calls the implicit ~CAIStateGroup_MinionReactToCrime COMDAT this TU emits (retail 0x008FE094) instead of an
//   external no landed row defines.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_MINIONREACTTOCRIME
#define FABLE_RETAIL_CAISTATEGROUP_MINIONREACTTOCRIME_R1_IMPLICIT_CTOR
#define FABLE_RETAIL_CAISTATEGROUP_MINIONREACTTOCRIME_R1_IMPLICIT_DTOR
// The deleting destructor of CIntelligentPointer<CThingBuilding> is speed-mode code in Fable.exe (0x0050F3A0), this file is size-mode code.
#include "engine/CIntelligentPointer.h"
#define FABLE_SPEED_DELETING_DTOR_ITEM CThingBuilding
#include "rebuild_abi.h"
#include "engine/CIntelligentPointer_SpeedDeletingDtor.h"
#include <stddef.h>
#include "fable_compiler.h"
#include "engine/CAIStateGroup_MinionReactToCrime.h"
class CAIStateGroup_MinionReactToCrimeFromSleep : public CAIStateGroup_MinionReactToCrime {
public:
    static CAIStateGroupBase* FABLE_FASTCALL Alloc();                   // 0x009028E3 Ego_r.pdb + FableWin.pdb
    virtual bool IsRunnable();                                          // slot 11 0x00958F00 Ego_r.pdb + FableWin.pdb ?IsRunnable@CAIStateGroup_MinionReactToCrimeFromSleep@@UAE_NXZ, the landed row 0x00958F00
};
FABLE_STATIC_ASSERT(sizeof(CAIStateGroup_MinionReactToCrimeFromSleep) == 0x24);

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_MinionReactToCrimeFromSleep::Alloc()
{
    return new CAIStateGroup_MinionReactToCrimeFromSleep;
}