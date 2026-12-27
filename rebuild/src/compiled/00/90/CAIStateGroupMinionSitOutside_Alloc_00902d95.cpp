// CAIStateGroup_MinionSitOutside::Alloc() -- the AI state-group factory: new CAIStateGroup_MinionSitOutside (operator new 0x00BFEA1A, 0x44 bytes) with its compiler-generated default constructor inlined (CAIStateGroup_MinionSitOnSeat's, inlined in turn): CAIStateGroup_MinionSitOnSeatBase::CAIStateGroup_MinionSitOnSeatBase 0x008FF247, then the CAIStateGroup_MinionSitOutside vftable 0x0128D00C
// Leaf: ?Alloc@CAIStateGroup_MinionSitOutside@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00902D95, 36 bytes (/Os: push esi ; push 0x44 ; call operator new ; mov esi,eax ; test esi,esi ; pop ecx ; je ; mov ecx,esi ;
//   call CAIStateGroup_MinionSitOnSeatBase::CAIStateGroup_MinionSitOnSeatBase ; mov dword ptr [esi],vftable ; mov eax,esi ; pop esi ; ret ; xor eax,eax ; pop esi ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_MinionSitOutside@@SIPAVCAIStateGroupBase@@XZ; push 0x44 = sizeof(CAIStateGroup_MinionSitOutside) (Ego_r.pdb,
//   header assert); vftable 0x0128D00C (RTTI .?AVCAIStateGroup_MinionSitOutside@@ : CAIStateGroup_MinionSitOnSeat).
// R1 (owner, 2026-12-06): Ego_r + FableWin mark CAIStateGroup_MinionSitOutside's default ctor compiler-generated (R1_CTOR_FLAGS.tsv): none declared, the implicit one inlines.
// Header: the existing FABLE_RETAIL_CAISTATEGROUP_MINIONSITOUTSIDE_VIRTUAL_MODEL over the landed SitOnSeat Alloc 0x00902D71's preamble (SitOnSeat / SitOnSeatBase
//   VIRTUAL_MODELs, REAL_POWNER, USESSEAT_VIRTUALS_PASS27), plus GETNAME_ALLOC.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_GETNAME_ALLOC
#define FABLE_RETAIL_CAISTATEGROUP_USESSEAT_VIRTUALS_PASS27
#define FABLE_RETAIL_CAISTATEGROUP_MINIONSITONSEATBASE_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_MINIONSITONSEATBASE_REAL_POWNER
#define FABLE_RETAIL_CAISTATEGROUP_MINIONSITONSEAT_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_MINIONSITOUTSIDE_VIRTUAL_MODEL
// The deleting destructor of CIntelligentPointer<CThing> is speed-mode code in Fable.exe (0x004A9710), this file is size-mode code.
#include "engine/CIntelligentPointer.h"
#define FABLE_SPEED_DELETING_DTOR_ITEM CThing
#include "engine/CIntelligentPointer_SpeedDeletingDtor.h"
#include "engine/CAIStateGroup_MinionSitOutside.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_MinionSitOutside::Alloc()
{
    return new CAIStateGroup_MinionSitOutside;
}