// CAIStateGroup_MinionSitAtInn::Alloc() -- the AI state-group factory: new CAIStateGroup_MinionSitAtInn (operator new 0x00BFEA1A, 0x3C bytes) with its compiler-generated default constructor inlined: CAIStateGroup_MinionSitOnSeatBase::CAIStateGroup_MinionSitOnSeatBase 0x008FF247, then the CAIStateGroup_MinionSitAtInn vftable 0x0128B624
// Leaf: ?Alloc@CAIStateGroup_MinionSitAtInn@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00902180, 36 bytes (/Os: push esi ; push 0x3c ; call operator new ; mov esi,eax ; test esi,esi ; pop ecx ; je ; mov ecx,esi ;
//   call CAIStateGroup_MinionSitOnSeatBase::CAIStateGroup_MinionSitOnSeatBase ; mov dword ptr [esi],vftable ; mov eax,esi ; pop esi ; ret ; xor eax,eax ; pop esi ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_MinionSitAtInn@@SIPAVCAIStateGroupBase@@XZ; push 0x3c = sizeof(CAIStateGroup_MinionSitAtInn) (Ego_r.pdb, header
//   assert); vftable 0x0128B624 (RTTI .?AVCAIStateGroup_MinionSitAtInn@@ : CAIStateGroup_MinionSitOnSeatBase).
// R1 (owner, 2026-12-06): Ego_r + FableWin mark CAIStateGroup_MinionSitAtInn's default ctor compiler-generated (R1_CTOR_FLAGS.tsv): none declared, the implicit one inlines;
//   the base's (also compiler-generated) stays out of line through its real CIntelligentPointer member (REAL_POWNER), as the landed SitAtHome Alloc 0x009021F9.
// Header: the retail branch of engine/CAIStateGroup_MinionSitAtInn.h with the new FABLE_RETAIL_CAISTATEGROUP_MINIONSITATINN_VIRTUAL_MODEL (the base from its
//   VIRTUAL_MODEL branch: retail slot order), the SitAtHome Alloc's preamble otherwise.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_USESSEAT_VIRTUALS_PASS27
#define FABLE_RETAIL_CAISTATEGROUP_MINIONSITONSEATBASE_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_MINIONSITONSEATBASE_REAL_POWNER
#define FABLE_RETAIL_CAISTATEGROUP_MINIONSITATINN
#define FABLE_RETAIL_CAISTATEGROUP_MINIONSITATINN_VIRTUAL_MODEL
#include "fable_compiler.h"
// The deleting destructor of CIntelligentPointer<CThing> is speed-mode code in Fable.exe (0x004A9710), this file is size-mode code.
#include "engine/CIntelligentPointer.h"
#define FABLE_SPEED_DELETING_DTOR_ITEM CThing
#include "engine/CIntelligentPointer_SpeedDeletingDtor.h"
#include "engine/CAIStateGroup_MinionSitAtInn.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_MinionSitAtInn::Alloc()
{
    return new CAIStateGroup_MinionSitAtInn;
}