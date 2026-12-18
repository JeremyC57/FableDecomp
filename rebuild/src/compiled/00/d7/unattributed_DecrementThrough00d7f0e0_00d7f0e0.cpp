// Leaf: ?OnPredicateFail@CHeroSoulsEnemy@CQ_HeroSoulsArenaScript@NScript@@EAEXXZ
// Retail 0x00D7F0E0 in CQ_HeroSoulsArenaScript
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR
#define FABLE_RETAIL_NSCRIPT
#include "engine/CQ_HeroSoulsArenaScript.h"

namespace NScript {

void CQ_HeroSoulsArenaScript::CHeroSoulsEnemy::OnPredicateFail()
{
    --ParentClass.CreatureCount;
}

} // namespace NScript
