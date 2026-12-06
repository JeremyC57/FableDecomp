// CAIStateGroup_RockTroll::Alloc() -- the AI state-group factory: new CAIStateGroup_RockTroll (operator new 0x00BFEA1A, 0x34 bytes) with its compiler-generated default constructor inlined: CAIStateGroup_TrollBase::CAIStateGroup_TrollBase 0x0090035D, then the CAIStateGroup_RockTroll vftable 0x0128D0A0
// Leaf: ?Alloc@CAIStateGroup_RockTroll@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00902DDD, 36 bytes (/Os: push esi ; push 0x34 ; call operator new ; mov esi,eax ; test esi,esi ; pop ecx ; je ; mov ecx,esi ;
//   call CAIStateGroup_TrollBase::CAIStateGroup_TrollBase ; mov dword ptr [esi],vftable ; mov eax,esi ; pop esi ; ret ; xor eax,eax ; pop esi ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_RockTroll@@SIPAVCAIStateGroupBase@@XZ; push 0x34 = sizeof(CAIStateGroup_RockTroll) (Ego_r.pdb, header assert); vftable 0x0128D0A0 (RTTI .?AVCAIStateGroup_RockTroll@@).
// R1 (owner, 2026-12-06): Ego_r + FableWin mark CAIStateGroup_RockTroll's default ctor compiler-generated (R1_CTOR_FLAGS.tsv), so the header declares none and
//   `new CAIStateGroup_RockTroll` inlines the implicit one, as retail does. Preamble: the landed includer CAIStateGroupRockTroll_GetStateGroupType_00902600.cpp, minimised (each dropped line leaves the preprocessed class unchanged).
//   Base: CAIStateGroup_TrollBase (ctor compiler-generated in Ego_r + FableWin) constructs a real CIntelligentPointer<CThingCreatureBase>
//   PEnemy (+0x14), so retail calls it out of line (0x0090035D): its retail branch FABLE_RETAIL_CAISTATEGROUP_TROLLBASE models that member
//   and _RTTI_DECLS its slot-7 IsTimingCritical (FableWin.pdb, 0x00900381). Attempt 1 (opaque base) inlined it: wrong call target.
#define FABLE_RETAIL_CAISTATEGROUP_ROCKTROLL_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_TROLLBASE_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_TROLLBASE
#define FABLE_RETAIL_CAISTATEGROUP_TROLLBASE_RTTI_DECLS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUP_GETNAME_ALLOC
#include "engine/CAIStateGroup_RockTroll.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_RockTroll::Alloc()
{
    return new CAIStateGroup_RockTroll;
}