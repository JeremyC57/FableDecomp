//
// Body ported onto the shared headers from the Codex pass 33 unit rows/00677970/respell/006fedb0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Flags: /O2 /Oy /W3
// Leaf: ?LogReaction@CReactionFrequencyTraits_PeriodicFrequency@@UAEXABVCThingAICreature@@_N@Z
#define FABLE_RETAIL_REACTIONFREQUENCYTRAITS_CLASS_CHAIN_PASS24
#define FABLE_RETAIL_OPINION_STRENGTH_PASS26
#include "engine/CReactionFrequencyTraits_PeriodicFrequency.h"
#include "engine/CWorld.h"

void CReactionFrequencyTraits_PeriodicFrequency::LogReaction(const CThingAICreature& creature, bool started)
{
    if (started) LastHappenedFrame=CWorld::GetFrame();
}
