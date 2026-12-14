// Flags: /O2 /Oy /W3
// Leaf: ??0CReactionFrequencyTraits_LinearTime@@QAE@MM@Z
#define FABLE_RETAIL_REACTIONFREQUENCYTRAITS_CLASS_CHAIN_PASS24
#define FABLE_RETAIL_OPINION_STRENGTH_PASS26
#include "engine/CReactionFrequencyTraits_LinearTime.h"

CReactionFrequencyTraits_LinearTime::CReactionFrequencyTraits_LinearTime(float minWait, float maxWait)
    : MinWait(minWait), WaitRange(maxWait - minWait)
{
}
