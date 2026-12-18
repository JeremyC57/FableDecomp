// Leaf: ?OnPredicateFail@CVictimsFather@CQ_RansomVictimScript@NScript@@EAEXXZ
// Retail 0x00DE1990 in CQ_RansomVictimScript
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_OUTOFLINE_CTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_OUTOFLINE_DTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_DTOR
#define FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR
#define FABLE_RETAIL_NSCRIPT
#include "engine/CQ_RansomVictimScript.h"

namespace NScript {

void CQ_RansomVictimScript::CVictimsFather::OnPredicateFail()
{
    bool killed = Me.MsgIsKilledBy("");
    if (killed)
        ParentClass.MissionFailed = true;
}

} // namespace NScript
