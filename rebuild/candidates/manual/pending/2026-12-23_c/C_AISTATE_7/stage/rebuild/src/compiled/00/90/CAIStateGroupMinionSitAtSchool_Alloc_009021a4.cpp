// CAIStateGroup_MinionSitAtSchool::Alloc() -- the AI state-group factory: new CAIStateGroup_MinionSitAtSchool (operator new 0x00BFEA1A, 0x3C bytes) with its compiler-generated default constructor inlined: CAIStateGroup_MinionSitOnSeatBase::CAIStateGroup_MinionSitOnSeatBase 0x008FF247 (out of line), then the CAIStateGroup_MinionSitAtSchool vftable 0x0128B674
// Leaf: ?Alloc@CAIStateGroup_MinionSitAtSchool@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x009021A4, 36 bytes (/Os: push esi ; push 0x3c ; call operator new ; mov esi,eax ; test esi,esi ; pop ecx ; je ; mov ecx,esi ;
//   call CAIStateGroup_MinionSitOnSeatBase::CAIStateGroup_MinionSitOnSeatBase ; mov dword ptr [esi],vftable ; mov eax,esi ; pop esi ; ret ; xor eax,eax ; pop esi ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_MinionSitAtSchool@@SIPAVCAIStateGroupBase@@XZ; push 0x3c = sizeof(CAIStateGroup_MinionSitAtSchool) (Ego_r.pdb); vftable 0x0128B674 (RTTI .?AVCAIStateGroup_MinionSitAtSchool@@).
// Class (account C, 2026-12-26): engine/CAIStateGroup_MinionSitAtSchool.h. Rule R1: both PDBs mark the default constructor as compiler-generated, the class declares none, and this object writes the constructor 0x008FF2EC, the class table 0x0128B674 and slot 0.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_USESSEAT_VIRTUALS_PASS27
#define FABLE_RETAIL_CAISTATEGROUP_MINIONSITONSEATBASE_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_MINIONSITONSEATBASE_REAL_POWNER
#include "rebuild_abi.h"
#include "engine/CIntelligentPointer.h"
#define FABLE_SPEED_DELETING_DTOR_ITEM CThing
#include "engine/CIntelligentPointer_SpeedDeletingDtor.h"      // the deleting destructor 0x004A9710 is compiled for speed
#include "engine/CAIStateGroup_MinionSitAtSchool.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_MinionSitAtSchool::Alloc()
{
    return new CAIStateGroup_MinionSitAtSchool;
}
