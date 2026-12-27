// CAIStateGroup_EatAtHome::Alloc() -- the AI state-group factory: new CAIStateGroup_EatAtHome (operator new 0x00BFEA1A, 0x4c bytes) with its compiler-generated default constructor inlined: CAIStateGroup_EatAtTable::CAIStateGroup_EatAtTable 0x009019AA (out of line), then the CAIStateGroup_EatAtHome vftable 0x0128D25C
// Leaf: ?Alloc@CAIStateGroup_EatAtHome@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00902E99, 36 bytes (/Os: push esi ; push 0x4c ; call operator new ; mov esi,eax ; test esi,esi ; pop ecx ; je ; mov ecx,esi ;
//   call CAIStateGroup_EatAtTable::CAIStateGroup_EatAtTable ; mov dword ptr [esi],vftable ; mov eax,esi ; pop esi ; ret ; xor eax,eax ; pop esi ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_EatAtHome@@SIPAVCAIStateGroupBase@@XZ; push 0x4c = sizeof(CAIStateGroup_EatAtHome) (Ego_r.pdb, header assert);
//   vftable 0x0128D25C (RTTI .?AVCAIStateGroup_EatAtHome@@).
// R1 (owner, 2026-12-06): Ego_r + FableWin mark the default ctors of CAIStateGroup_EatAtHome and of its base CAIStateGroup_EatAtTable compiler-generated
//   (ctorq.py), so neither class declares one. `new CAIStateGroup_EatAtHome` inlines the implicit EatAtHome ctor, as retail does; the implicit
//   EatAtTable ctor stays out of line (its real CIntelligentPointer<CThing> Table member; BEH8 intermediate-base recipe): ??0CAIStateGroup_EatAtTable@@QAE@XZ,
//   the landed row 0x009019AA. Layout and virtuals: engine/CAIStateGroup_EatAtHome.h _VIRTUAL_MODEL on engine/CAIStateGroup_EatAtTable.h (agent BEH11);
//   the Alloc declaration is the add-only opt-in FABLE_RETAIL_CAISTATEGROUP_EATATHOME_ALLOC_DECLS (agent BEH12).
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUP_EATATHOME_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_EATATHOME_ALLOC_DECLS
// The deleting destructor of CIntelligentPointer<CThing> is speed-mode code in Fable.exe (0x004A9710), this file is size-mode code.
#include "engine/CIntelligentPointer.h"
#define FABLE_SPEED_DELETING_DTOR_ITEM CThing
#include "engine/CIntelligentPointer_SpeedDeletingDtor.h"
#include "engine/CAIStateGroup_EatAtHome.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_EatAtHome::Alloc()
{
    return new CAIStateGroup_EatAtHome;
}