// CAIStateGroup_HoverAttackUnlessTargetIsFleeing::IsRunnableLeaf @ 0x0091e480
// Leaf: ?IsRunnableLeaf@CAIStateGroup_HoverAttackUnlessTargetIsFleeing@@MAE_NXZ
// Naming (agent BEH59 rS4, 2026-12-07): respelt from the made-up stand-in ?IsRunnableLeaf@CAIStateGroup_HoverAttackUnlessTargetIsFleeing_Methods@@QAE_NXZ to the PDB
//   ?IsRunnableLeaf@CAIStateGroup_HoverAttackUnlessTargetIsFleeing@@MAE_NXZ (Ego_r + FableWin; protected virtual), as the vftable 0x0128C694 binds it at slot 15. The class is
//   the shared header's FABLE_RETAIL_CAISTATEGROUP_HOVERATTACKUNLESSTARGETISFLEEING_VIRTUAL_MODEL (the landed sibling rows' preamble). The out-of-line helper 0x0091E270 keeps its
//   landed binding ?IsTargetFleeing@CAIStateGroup_HoverAttackUnlessTargetIsFleeing_Methods@@QAE_NXZ (a stand-in kept, through the row-local _Methods view; descriptive,
//   NAME_FIXES: likely the PDB protected ?IsEnemyRunningAway@CAIStateGroup_HoverAttack@@IBE_NXZ, not proven here).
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
#include "engine/CAIStateGroup_HoverAttackUnlessTargetIsFleeing.h"
struct CAIStateGroup_HoverAttackUnlessTargetIsFleeing_Methods : CAIStateGroup_HoverAttackUnlessTargetIsFleeing {
    // out-of-line helper (defined in another translation unit) so the
    // compiler emits a plain 'call' with a relocation.
    bool IsTargetFleeing();
};

bool CAIStateGroup_HoverAttackUnlessTargetIsFleeing::IsRunnableLeaf()
{
    return !((CAIStateGroup_HoverAttackUnlessTargetIsFleeing_Methods*)this)->IsTargetFleeing();
}
