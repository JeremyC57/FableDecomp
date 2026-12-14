// Flags: /O2 /Oy /W3
// Leaf: ??0CReactionFrequencyTraits_ControlledCount@@QAE@KMM_N@Z
#define FABLE_RETAIL_REACTIONFREQUENCYTRAITS_CLASS_CHAIN_PASS24
#define FABLE_RETAIL_OPINION_STRENGTH_PASS26
#include "engine/CReactionFrequencyTraits_ControlledCount.h"
#include "engine/CMainGameComponent.h"

CReactionFrequencyTraits_ControlledCount::CReactionFrequencyTraits_ControlledCount(unsigned long maxCount,
        float minGapSeconds, float rechargeSeconds, bool allowIndividualRepeats)
    : AllowIndividualRepeats(allowIndividualRepeats),
      PLastReactionCreature(0),
      InRisingPhase(false),
      MinGapFrames((unsigned long)(CMainGameComponent::GetConstantFPS() * minGapSeconds)),
      CurrentAvailableCount((float)maxCount),
      MaxCount((float)maxCount),
      FrameLastStarted(0),
      FrameLastRecharged(0)
{
    CountRechargePerFrame = rechargeSeconds > 0.0f ? MaxCount / (CMainGameComponent::GetConstantFPS() * rechargeSeconds) : MaxCount;
    InvMaxCount = 1.0f / MaxCount;
}
