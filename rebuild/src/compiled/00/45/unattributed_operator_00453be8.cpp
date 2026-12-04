// Leaf: ??4CCoopSpiritDef@@QAEAAV0@ABV0@@Z
#define FABLE_RETAIL_CTCCOOPSPIRIT_DEF
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include "rebuild_abi.h"
#include "fable_string.h"
#include "engine/CCoopSpiritDef.h"
#pragma optimize("s", on)

CCoopSpiritDef& CCoopSpiritDef::operator=(const CCoopSpiritDef& other)
{
    CSubDefClassBase::operator=(other);
    OnHitParticle = other.OnHitParticle;
    OnStrikeParticle = other.OnStrikeParticle;
    DefaultParticle = other.DefaultParticle;
    AttackTargetParticle = other.AttackTargetParticle;
    MeleeTargetRange = other.MeleeTargetRange;
    return *this;
}