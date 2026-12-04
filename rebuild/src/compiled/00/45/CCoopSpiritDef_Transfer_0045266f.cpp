// Leaf: ?Transfer@CCoopSpiritDef@@UAEXAAVCPersistContext@@@Z
#define FABLE_RETAIL_CTCCOOPSPIRIT_DEF
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include "rebuild_abi.h"
#include "fable_string.h"
#include "engine/CCoopSpiritDef.h"
#include "engine/CPersistContext.h"
#pragma optimize("s", on)

void CCoopSpiritDef::Transfer(CPersistContext& context)
{
    context.Transfer(OnHitParticle);
    context.Transfer(OnStrikeParticle);
    context.Transfer(DefaultParticle);
    context.Transfer(MeleeTargetRange);
    context.Transfer(AttackTargetParticle);
}