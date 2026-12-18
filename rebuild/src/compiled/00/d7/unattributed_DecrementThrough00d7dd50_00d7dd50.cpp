// Leaf: ?OnPredicateFail@CSummonerToKill@CQ_HeroSoulsArenaScript@NScript@@EAEXXZ
// Retail 0x00D7DD50 in CQ_HeroSoulsArenaScript
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR
#define FABLE_RETAIL_NSCRIPT
#include "engine/CQ_HeroSoulsArenaScript.h"

namespace NScript {

void CQ_HeroSoulsArenaScript::CSummonerToKill::OnPredicateFail()
{
    --ParentClass.CreatureCount;
}

} // namespace NScript
