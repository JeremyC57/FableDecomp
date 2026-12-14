// Leaf: ?OnPersist@CQ_NewOakValeIntroScript@NScript@@UAEXAAVCPersistContext@@@Z
// Flags: /O2 /Oy /W3
// Ego_r 00DE7C60 and FableWin 03804C80. Slot 4 of the quest table.
// The persisted key agrees with the boolean at +0x50 reset by Init.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#include "engine/CQ_NewOakValeIntroScript.h"
#include "engine/CPersistContext.h"

void NScript::CQ_NewOakValeIntroScript::OnPersist(CPersistContext& context)
{
    context.Transfer("AttackOver", AttackOver, false);
}
