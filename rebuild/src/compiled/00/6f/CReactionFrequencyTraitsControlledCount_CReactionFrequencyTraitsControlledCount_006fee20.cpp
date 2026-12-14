// CReactionFrequencyTraits_ControlledCount::CReactionFrequencyTraits_ControlledCount(unsigned long maxCount, float minGapSeconds, float rechargeSeconds, bool allowIndividualRepeats) -- vtable, the repeat flags, the gap in frames at the constant FPS, the count at maximum, and the per-frame recharge and inverse maximum
// Leaf: ??0CReactionFrequencyTraits_ControlledCount@@QAE@KMM_N@Z
// Flags: /O2 /Oy /W3
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006FEE20, length 129 bytes, thiscall `ret 10h` (vftable 0x01264B94).
// Name: Ego_r + FableWin ??0CReactionFrequencyTraits_ControlledCount@@QAE@KMM_N@Z. Pass 33 kit g55 respelled the landed row from its row-local
//   polymorphic model CReactionFrequencyTraits_ControlledCountRetail (NAME_FIXES) onto the shared engine/CReactionFrequencyTraits_ControlledCount.h
//   class chain and engine/CMainGameComponent.h (GetConstantFPS) (body: Codex pass 33 respell unit, read as data); the vftable it stores is
//   now ??_7CReactionFrequencyTraits_ControlledCount@@6B@.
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
