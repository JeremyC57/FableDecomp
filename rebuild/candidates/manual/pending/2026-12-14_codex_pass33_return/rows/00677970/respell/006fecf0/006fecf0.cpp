// Flags: /O2 /Oy /W3
// Leaf: ?LogReaction@CReactionFrequencyTraits_LinearTime@@UAEXABVCThingAICreature@@_N@Z
#define FABLE_RETAIL_REACTIONFREQUENCYTRAITS_CLASS_CHAIN_PASS24
#define FABLE_RETAIL_OPINION_STRENGTH_PASS26
#include "engine/CReactionFrequencyTraits_LinearTime.h"
#include "engine/CWorld.h"

void CReactionFrequencyTraits_LinearTime::LogReaction(const CThingAICreature& creature, bool started)
{
    FrameHappened=CWorld::GetFrame();
}
