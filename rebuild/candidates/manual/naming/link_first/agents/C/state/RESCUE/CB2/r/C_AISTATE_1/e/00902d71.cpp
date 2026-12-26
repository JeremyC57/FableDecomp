// CAIStateGroup_MinionSitOnSeat::Alloc() -- the AI state-group factory: new CAIStateGroup_MinionSitOnSeat (operator new 0x00BFEA1A, 0x40 bytes) with its compiler-generated default constructor inlined: CAIStateGroup_MinionSitOnSeatBase::CAIStateGroup_MinionSitOnSeatBase 0x008FF247 (out of line), then the CAIStateGroup_MinionSitOnSeat vftable 0x0128CFBC
// Leaf: ?Alloc@CAIStateGroup_MinionSitOnSeat@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00902D71, 36 bytes (/Os: push esi ; push 0x40 ; call operator new ; mov esi,eax ; test esi,esi ; pop ecx ; je ; mov ecx,esi ;
//   call CAIStateGroup_MinionSitOnSeatBase::CAIStateGroup_MinionSitOnSeatBase ; mov dword ptr [esi],vftable ; mov eax,esi ; pop esi ; ret ; xor eax,eax ; pop esi ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_MinionSitOnSeat@@SIPAVCAIStateGroupBase@@XZ; push 0x40 = sizeof(CAIStateGroup_MinionSitOnSeat) (Ego_r.pdb, header assert);
//   vftable 0x0128CFBC (RTTI .?AVCAIStateGroup_MinionSitOnSeat@@).
// R1 (owner, 2026-12-06): Ego_r + FableWin mark the default ctors of CAIStateGroup_MinionSitOnSeat and CAIStateGroup_MinionSitOnSeatBase compiler-generated
//   (ctorq.py), so none is declared. `new CAIStateGroup_MinionSitOnSeat` inlines the implicit ctor chain down to MinionSitOnSeatBase, as retail does (the POD members
//   are not initialised); the implicit MinionSitOnSeatBase ctor stays out of line because of its real CIntelligentPointer<CThing> POwner member (BEH8
//   intermediate-base recipe, the landed opt-in FABLE_RETAIL_CAISTATEGROUP_MINIONSITONSEATBASE_REAL_POWNER as in the landed MinionSitAtWork Alloc 0x0090215C):
//   ??0CAIStateGroup_MinionSitOnSeatBase@@QAE@XZ, the landed row 0x008FF247. Layout and virtuals: engine/CAIStateGroup_MinionSitOnSeat.h _VIRTUAL_MODEL;
//   Alloc: FABLE_RETAIL_CAISTATEGROUP_GETNAME_ALLOC.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_GETNAME_ALLOC
#define FABLE_RETAIL_CAISTATEGROUP_USESSEAT_VIRTUALS_PASS27
#define FABLE_RETAIL_CAISTATEGROUP_MINIONSITONSEATBASE_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_MINIONSITONSEATBASE_REAL_POWNER
#define FABLE_RETAIL_CAISTATEGROUP_MINIONSITONSEAT_VIRTUAL_MODEL
// The deleting destructor of CIntelligentPointer<CThing> is speed-mode code in Fable.exe (0x004A9710), this file is size-mode code.
#include "engine/CIntelligentPointer.h"
#define FABLE_SPEED_DELETING_DTOR_ITEM CThing
#include "engine/CIntelligentPointer_SpeedDeletingDtor.h"
#include "engine/CAIStateGroup_MinionSitOnSeat.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_MinionSitOnSeat::Alloc()
{
    return new CAIStateGroup_MinionSitOnSeat;
}