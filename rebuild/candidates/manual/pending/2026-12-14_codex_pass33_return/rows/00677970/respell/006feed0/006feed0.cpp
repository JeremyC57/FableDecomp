// Flags: /O2 /Oy /W3
// Leaf: ?LogReaction@CReactionFrequencyTraits_ControlledCount@@UAEXABVCThingAICreature@@_N@Z
#define FABLE_RETAIL_REACTIONFREQUENCYTRAITS_CLASS_CHAIN_PASS24
#define FABLE_RETAIL_OPINION_STRENGTH_PASS26
#include "engine/CReactionFrequencyTraits_ControlledCount.h"
#include "engine/CWorld.h"

void CReactionFrequencyTraits_ControlledCount::LogReaction(const CThingAICreature& creature, bool started)
{
    if (started) {
        unsigned long frame = CWorld::GetFrame();
        PLastReactionCreature = const_cast<CThingAICreature*>(&creature);
        FrameLastStarted = frame;
        CurrentAvailableCount -= 1.0f;
        CurrentAvailableCount = CurrentAvailableCount > MaxCount ? MaxCount : CurrentAvailableCount;
        if (CurrentAvailableCount <= 0.0f) {
            InRisingPhase = true;
            FrameLastRecharged = frame;
        }
    }
}
