// CTCBerserk::GetBerserkDamageToEnemyMultiplier() const
// Leaf: ?GetBerserkDamageToEnemyMultiplier@CTCBerserk@@QBEMXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0078BE50.
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBERSERK_HIT_EFFECT
#define FABLE_RETAIL_CTCBERSERK_DAMAGE_DECAPITATE_ONE
#include "engine/C3DVector.h"
#include "engine/CTCBerserk.h"

float CTCBerserk::GetBerserkDamageToEnemyMultiplier() const
{
    return BerserkDamageToEnemy;
}
