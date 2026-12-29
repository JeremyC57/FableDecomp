// CTCCreatureGroupBoastingCrowd::OnNoBoastsRemain() -- sends the crowd back when it is not offline: the last boast is over.
// Leaf: ?OnNoBoastsRemain@CTCCreatureGroupBoastingCrowd@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00784B20. Name: Ego_r.pdb and FableWin.pdb. Callee: OnHeroLeaveBoastingArea 0x007846B0, as a jump.
// Layout: CrowdState +0x2C (EBCS_OFFLINE = 0).
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBOASTINGCROWDCONTROL
#define FABLE_RETAIL_CROWD_STATE_PASS33
#include "engine/ETCInterfaceType.h"
#include "engine/CTCCreatureGroupBoastingCrowd.h"

void CTCCreatureGroupBoastingCrowd::OnNoBoastsRemain()
{
    if (CrowdState != EBCS_OFFLINE)
        OnHeroLeaveBoastingArea();
}
