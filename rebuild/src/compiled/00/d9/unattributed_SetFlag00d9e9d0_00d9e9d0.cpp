// Leaf: ?OnPredicateFail@CBriarRose@CQ_MinionCampScript@NScript@@EAEXXZ
// Retail 0x00D9E9D0 in CQ_MinionCampScript
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#include "engine/C3DVector.h"
#include "engine/CRGBColour.h"
#include "engine/CQ_MinionCampScript.h"

namespace NScript {

void CQ_MinionCampScript::CBriarRose::OnPredicateFail()
{
    ParentClass.MissionFailed = true;
}

} // namespace NScript
