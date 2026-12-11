// CAIStateGroup_HoverAttackUnlessTargetIsFleeing::IsRunnableLeaf @ 0x0091e480
// Leaf: ?IsRunnableLeaf@CAIStateGroup_HoverAttackUnlessTargetIsFleeing@@MAE_NXZ
// Naming (agent BEH59 rS4, 2026-12-07): respelt from the made-up stand-in ?IsRunnableLeaf@CAIStateGroup_HoverAttackUnlessTargetIsFleeing_Methods@@QAE_NXZ to the PDB
//   ?IsRunnableLeaf@CAIStateGroup_HoverAttackUnlessTargetIsFleeing@@MAE_NXZ (Ego_r + FableWin; protected virtual), as the vftable 0x0128C694 binds it at slot 15. The class is
//   the shared header's FABLE_RETAIL_CAISTATEGROUP_HOVERATTACKUNLESSTARGETISFLEEING_VIRTUAL_MODEL (the landed sibling rows' preamble).
// Naming (C32X unit b1, 2026-12-11): the callee 0x0091E270 is the PDB protected const ?IsEnemyRunningAway@CAIStateGroup_HoverAttack@@IBE_NXZ
//   (Ego_r 0x00941B40 / FableWin 0x02C0E090, each immediately before this row's ?IsRunnableLeaf@CAIStateGroup_HoverAttackUnlessTargetIsFleeing@@MAE_NXZ,
//   as retail 0x0091E270 precedes 0x0091E480; the Codex pass 32 row 0x0091E270 defines it), declared by the shared header's
//   FABLE_RETAIL_HOVER_ENEMY_FLEEING_PASS32; was the stand-in ?IsTargetFleeing@CAIStateGroup_HoverAttackUnlessTargetIsFleeing_Methods@@QAE_NXZ.
// retail:
//   call 0x91e270      ; helper returning bool in al
//   neg al ; sbb eax,eax ; inc eax   ; eax = !al
//   ret
// => return !helper(this);
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE
#define FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE_VSLOTS
#define FABLE_RETAIL_CAISTATEGROUP_HOVERATTACKUNLESSTARGETISFLEEING_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_HOVERATTACK_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_HOVERMOVEMENTBASE_MOVETOPOSANDFACEPOS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_HOVER_ENEMY_FLEEING_PASS32
#include "engine/CAIStateGroup_HoverAttackUnlessTargetIsFleeing.h"
bool CAIStateGroup_HoverAttackUnlessTargetIsFleeing::IsRunnableLeaf()
{
    return !IsEnemyRunningAway();
}
