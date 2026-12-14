// Flags: /O2 /Oy /W3
// Leaf: ?CalculateWeight@CReactionFrequencyTraits_LinearTime@@UAEMPBVCThingAICreature@@@Z
#define FABLE_RETAIL_REACTIONFREQUENCYTRAITS_CLASS_CHAIN_PASS24
#define FABLE_RETAIL_OPINION_STRENGTH_PASS26
#include "engine/CReactionFrequencyTraits_LinearTime.h"
#include "engine/CWorld.h"

inline const float& Clamp(const float& v, const float& lo, const float& hi)
{
    if (v < lo)
        return lo;
    if (v > hi)
        return hi;
    return v;
}

float CReactionFrequencyTraits_LinearTime::CalculateWeight(const CThingAICreature* creature)
{
    float elapsed = (float)(CWorld::GetFrame() - FrameHappened);
    return Clamp((elapsed - MinWait) / WaitRange, 0.0f, 1.0f);
}
