// CAIStateGroup_VersusRockTroll::Alloc() -- the AI state-group factory: new CAIStateGroup_VersusRockTroll (operator new 0x00BFEA1A, 0x20 bytes) with its compiler-generated default constructor inlined: CAIStateGroup_VersusEnemyBase::CAIStateGroup_VersusEnemyBase 0x009013FA, then the CAIStateGroup_VersusRockTroll vftable 0x0128D21C
// Leaf: ?Alloc@CAIStateGroup_VersusRockTroll@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00902E75, 36 bytes (/Os: push esi ; push 0x20 ; call operator new ; mov esi,eax ; test esi,esi ; pop ecx ; je ; mov ecx,esi ;
//   call CAIStateGroup_VersusEnemyBase::CAIStateGroup_VersusEnemyBase ; mov dword ptr [esi],vftable ; mov eax,esi ; pop esi ; ret ; xor eax,eax ; pop esi ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_VersusRockTroll@@SIPAVCAIStateGroupBase@@XZ; push 0x20 = sizeof(CAIStateGroup_VersusRockTroll)
//   (Ego_r.pdb, header assert); vftable 0x0128D21C (RTTI .?AVCAIStateGroup_VersusRockTroll@@).
// R1 (owner, 2026-12-06): Ego_r + FableWin mark CAIStateGroup_VersusRockTroll's default ctor compiler-generated (R1_CTOR_FLAGS.tsv), so the header declares none and
//   `new CAIStateGroup_VersusRockTroll` inlines the implicit one, as retail does. Preamble: the landed sibling 0x00902BA2 (VersusScorpionKing::Alloc) base set plus the
//   VersusEnemyBase vftable opt-ins (RTTI_DECLS slot 8, ONACTIVATE slot 2, ONREPLACE slot 10) and the add-only FABLE_RETAIL_CAISTATEGROUP_VERSUSROCKTROLL_R1_DECLS
//   (slot 11 IsRunnable and the Alloc declaration).
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUP_VERSUSENEMYBASE
#define FABLE_RETAIL_CAISTATEGROUP_VERSUSENEMYBASE_RTTI_DECLS
#define FABLE_RETAIL_CAISTATEGROUP_VERSUSENEMYBASE_ONACTIVATE
#define FABLE_RETAIL_CAISTATEGROUP_VERSUSENEMYBASE_ONREPLACE
#define FABLE_RETAIL_VERSUS_ENEMY_ACTIONS_PASS29
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CAISTATEGROUP_VERSUSROCKTROLL_R1_DECLS
#include "engine/CAIStateGroupBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/C3DVector.h"
#include "engine/CAIStateGroup_VersusEnemyBase.h"
#include "engine/CAIStateGroup_VersusRockTroll.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_VersusRockTroll::Alloc()
{
    return new CAIStateGroup_VersusRockTroll;
}