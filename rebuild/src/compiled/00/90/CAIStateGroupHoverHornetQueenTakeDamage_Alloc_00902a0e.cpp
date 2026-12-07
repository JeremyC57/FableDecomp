// CAIStateGroup_HoverHornetQueenTakeDamage::Alloc() -- the AI state-group factory: new CAIStateGroup_HoverHornetQueenTakeDamage (operator new 0x00BFEA1A, 0x28 bytes) with its compiler-generated default constructor inlined: CAIStateGroup_EnemyCreatureBase::CAIStateGroup_EnemyCreatureBase 0x008FF720, then the CAIStateGroup_HoverHornetQueenTakeDamage vftable 0x0128C7B4
// Leaf: ?Alloc@CAIStateGroup_HoverHornetQueenTakeDamage@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00902A0E, 36 bytes (/Os: push esi ; push 0x28 ; call operator new ; mov esi,eax ; test esi,esi ; pop ecx ; je ; mov ecx,esi ;
//   call CAIStateGroup_EnemyCreatureBase::CAIStateGroup_EnemyCreatureBase ; mov dword ptr [esi],vftable ; mov eax,esi ; pop esi ; ret ; xor eax,eax ; pop esi ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_HoverHornetQueenTakeDamage@@SIPAVCAIStateGroupBase@@XZ; push 0x28 = sizeof(CAIStateGroup_HoverHornetQueenTakeDamage) (Ego_r.pdb, header assert); vftable 0x0128C7B4 (RTTI .?AVCAIStateGroup_HoverHornetQueenTakeDamage@@).
// R1 (owner, 2026-12-06): Ego_r + FableWin mark CAIStateGroup_HoverHornetQueenTakeDamage's default ctor compiler-generated (R1_CTOR_FLAGS.tsv), so the header declares none and
//   `new CAIStateGroup_HoverHornetQueenTakeDamage` inlines the implicit one, as retail does. Preamble: the landed includer CAIStateGroupHoverHornetQueenTakeDamage_GetStateGroupType_00900d78.cpp, minimised (each dropped line leaves the preprocessed class unchanged).
#define FABLE_RETAIL_CAISTATEGROUP_HOVERHORNETQUEENTAKEDAMAGE_VIRTUAL_MODEL
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE
#define FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE_VSLOTS
#define FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE_PURE_ISCOMBATSTATEGROUP
#define FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE_RTTI_DECLS
#define FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE_OVERRIDES
#define FABLE_RETAIL_CAISTATEGROUP_HOVERMOVEMENTBASE_MOVETOPOSANDFACEPOS
#define FABLE_RETAIL_CAISTATEGROUP_HOVERMOVEMENTBASE_INLINE_DTOR
#define FABLE_RETAIL_CAISTATEGROUP_GETNAME_ALLOC
#include "engine/CAIStateGroup_HoverHornetQueenTakeDamage.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_HoverHornetQueenTakeDamage::Alloc()
{
    return new CAIStateGroup_HoverHornetQueenTakeDamage;
}