// CTCBerserk::GetSuperRumble(float& level, float& smoothness, float& attack, float& decay) const -- the rumble values with the def's release deltas added
// Leaf: ?GetSuperRumble@CTCBerserk@@QBEXAAM000@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0078BE70, length 75 bytes (+ int3 padding).
// Shape: `def->x + member` loads the def value first; PDef is re-read for every output because the store through each float reference may alias it.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBERSERK_HIT_EFFECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBERSERK_CANBERSERKBLOCK
#define FABLE_RETAIL_CTCBERSERK_GETSUPERRUMBLE_ONE
#include "engine/CThing.h"
#include "engine/CTCBerserk.h"
#include "engine/CSpecialAbilitiesBerserkDef.h"

void CTCBerserk::GetSuperRumble(float& level, float& smoothness, float& attack, float& decay) const
{
    level = PDef->RumbleReleaseLevelDelta + RumbleLevel;
    smoothness = PDef->RumbleReleaseSmoothnessDelta + RumbleSmoothness;
    attack = PDef->RumbleReleaseAttackDelta + RumbleAttack;
    decay = PDef->RumbleReleaseDecayDelta + RumbleDecay;
}
