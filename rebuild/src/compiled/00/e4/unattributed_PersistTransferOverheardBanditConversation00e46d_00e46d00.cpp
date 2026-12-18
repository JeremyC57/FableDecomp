// Leaf: ?OnPersist@CV_BanditCampPathScript@NScript@@UAEXAAVCPersistContext@@@Z
// Retail 0x00E46D00 in CV_BanditCampPathScript
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#include "engine/CV_BanditCampPathScript.h"
#include "engine/CPersistContext.h"

namespace NScript {

void CV_BanditCampPathScript::OnPersist(CPersistContext& context)
{
    context.Transfer("OverheardBanditConversation", OverheardBanditConversation, false);
}

} // namespace NScript
