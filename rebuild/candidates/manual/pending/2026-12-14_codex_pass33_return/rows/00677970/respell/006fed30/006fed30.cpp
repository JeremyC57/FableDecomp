// Flags: /O2 /Oy /W3
// Leaf: ??0CReactionFrequencyTraits_PeriodicFrequency@@QAE@MMMM@Z
#define FABLE_RETAIL_REACTIONFREQUENCYTRAITS_CLASS_CHAIN_PASS24
#define FABLE_RETAIL_OPINION_STRENGTH_PASS26
#include "engine/CReactionFrequencyTraits_PeriodicFrequency.h"
#include "engine/CMainGameComponent.h"

CReactionFrequencyTraits_PeriodicFrequency::CReactionFrequencyTraits_PeriodicFrequency(float rampUpTime, float cutoffInterval,
                                                                                       float lowFreqPerMin, float highFreqPerMin)
    : LowFreqPerMin(lowFreqPerMin), HighLowFreqInterval(highFreqPerMin - lowFreqPerMin), FramesPerMinute(CMainGameComponent::GetConstantFPS() * 60)
{
    RampUpTimeFrames = (unsigned long)(CMainGameComponent::GetConstantFPS() * rampUpTime);
    CutoffIntervalFrames = (unsigned long)((rampUpTime + cutoffInterval) * CMainGameComponent::GetConstantFPS());
    LastCutoffFrame = 0;
}
