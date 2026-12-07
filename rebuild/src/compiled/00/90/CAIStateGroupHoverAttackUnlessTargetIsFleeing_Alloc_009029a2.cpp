// CAIStateGroup_HoverAttackUnlessTargetIsFleeing::Alloc() -- the AI state-group factory: new CAIStateGroup_HoverAttackUnlessTargetIsFleeing (operator new 0x00BFEA1A, 0x1C bytes) with its compiler-generated default constructor inlined: CAIStateGroup_EnemyCreatureBase::CAIStateGroup_EnemyCreatureBase 0x008FF720, then the vftable 0x0128C694
// Leaf: ?Alloc@CAIStateGroup_HoverAttackUnlessTargetIsFleeing@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x009029A2, 36 bytes (/Os: push esi ; push 0x1c ; call operator new ; mov esi,eax ; test esi,esi ; pop ecx ; je ; mov ecx,esi ;
//   call CAIStateGroup_EnemyCreatureBase::CAIStateGroup_EnemyCreatureBase ; mov dword ptr [esi],vftable ; mov eax,esi ; pop esi ; ret ; xor eax,eax ; pop esi ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_HoverAttackUnlessTargetIsFleeing@@SIPAVCAIStateGroupBase@@XZ; push 0x1c = sizeof(CAIStateGroup_HoverAttackUnlessTargetIsFleeing)
//   (Ego_r.pdb, header assert); vftable 0x0128C694 (RTTI .?AVCAIStateGroup_HoverAttackUnlessTargetIsFleeing@@).
// R1 (owner, 2026-12-06): Ego_r + FableWin mark the class's default ctor compiler-generated (R1_CTOR_FLAGS.tsv), so the header declares none and the `new` inlines the
//   implicit one (and HoverAttack's / HoverMovementBase's), as retail does. Preamble: the landed sibling CAIStateGroup_HoverAttackArea::Alloc 0x009029EA's, with this class's
//   FABLE_RETAIL_CAISTATEGROUP_HOVERATTACKUNLESSTARGETISFLEEING_VIRTUAL_MODEL for HOVERATTACKAREA's.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/fable_ai_action_enums.h"
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE
#define FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE_VSLOTS
#define FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE_PURE_ISCOMBATSTATEGROUP
#define FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE_RTTI_DECLS
#define FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE_OVERRIDES
#define FABLE_RETAIL_CAISTATEGROUP_HOVERMOVEMENTBASE_MOVETOPOSANDFACEPOS
#define FABLE_RETAIL_CAISTATEGROUP_HOVERMOVEMENTBASE_INLINE_DTOR
#define FABLE_RETAIL_CAISTATEGROUP_GETNAME_ALLOC
#define FABLE_RETAIL_CAISTATEGROUP_HOVERATTACK_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_HOVERATTACKUNLESSTARGETISFLEEING_VIRTUAL_MODEL
#include "engine/CAIStateGroup_HoverAttackUnlessTargetIsFleeing.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_HoverAttackUnlessTargetIsFleeing::Alloc()
{
    return new CAIStateGroup_HoverAttackUnlessTargetIsFleeing;
}