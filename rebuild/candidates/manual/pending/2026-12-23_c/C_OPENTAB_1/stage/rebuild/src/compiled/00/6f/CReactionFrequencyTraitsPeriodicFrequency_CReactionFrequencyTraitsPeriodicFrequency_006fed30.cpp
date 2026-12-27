// CReactionFrequencyTraits_PeriodicFrequency::CReactionFrequencyTraits_PeriodicFrequency -- turns the times into frames of the game's constant frame rate
// Leaf: ??0CReactionFrequencyTraits_PeriodicFrequency@@QAE@MMMM@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006FED30, thiscall, `ret 10h`; stores the class table 0x01264B7C (RTTI: CReactionFrequencyTraits_PeriodicFrequency : CReactionFrequencyTraits).
// Names: Ego_r.pdb, FableWin.pdb and Ego_d.pdb. Data: CMainGameComponent::ConstantFPS 0x01375550.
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
