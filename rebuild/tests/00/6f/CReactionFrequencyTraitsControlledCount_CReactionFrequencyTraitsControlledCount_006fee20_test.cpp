#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_REACTIONFREQUENCYTRAITS_CLASS_CHAIN_PASS24
#define FABLE_RETAIL_OPINION_STRENGTH_PASS26
#include "engine/CReactionFrequencyTraits_ControlledCount.h"
#include "engine/CMainGameComponent.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <new>
#include <float.h>

#ifndef FABLE_TEST_FREQUENCY_REAL_VIRTUALS
inline float CReactionFrequencyTraits_ControlledCount::CalculateWeight(const CThingAICreature*) { return 0; }
inline void CReactionFrequencyTraits_ControlledCount::LogReaction(const CThingAICreature&,bool) {}
inline EReactionFrequencyType CReactionFrequencyTraits_ControlledCount::GetType() const { return REACTION_FREQUENCY_CONTROLLED_COUNT; }
inline void CReactionFrequencyTraits_ControlledCount::TransferBinaryIn(CMemoryDataInputStream&) {}
inline void CReactionFrequencyTraits_ControlledCount::TransferBinaryOut(CDataOutputStream&) const {}
#endif

long CMainGameComponent::ConstantFPS = 30;
class TestFrameRate : public CMainGameComponent {
public:
    static void Set(long rate) { ConstantFPS = rate; }
};
int main() {
    const unsigned long counts[] = {0, 1, 2, 3, 12, 79, 1001, 32768, 0x80000001UL, 0xffffffffUL};
    const float recharge[] = {-16, -.25f, 0, .125f, 1, 7.5f, 16, 300};
    unsigned cases = 0;
    for (long fps = 1; fps <= 91; fps += 5) {
        TestFrameRate::Set(fps);
        for (unsigned n = 0; n < sizeof(counts)/sizeof(counts[0]); ++n)
        for (unsigned k = 0; k < sizeof(recharge)/sizeof(recharge[0]); ++k)
        for (unsigned g = 0; g < 16; ++g)
        for (unsigned r = 0; r < 2; ++r) {
            unsigned long storage[sizeof(CReactionFrequencyTraits_ControlledCount)/4];
            memset(storage, 0xa5, sizeof(storage));
            float gap = float(g) * .375f;
            CReactionFrequencyTraits_ControlledCount* value = new (storage)
                CReactionFrequencyTraits_ControlledCount(counts[n], gap, recharge[k], r != 0);
            const float available = float(counts[n]);
            const float rate = recharge[k] <= 0 ? available :
                float(double(available)/(double(fps)*recharge[k]));
            assert(value->AllowIndividualRepeats == (r != 0));
            assert(value->PLastReactionCreature == 0 && !value->InRisingPhase);
            assert(value->MinGapFrames == (unsigned long)(double(fps)*gap));
            assert(value->CurrentAvailableCount == available && value->MaxCount == available);
            assert(value->CountRechargePerFrame == rate);
            if (counts[n]) { float inv = float(1.0/double(available)); assert(value->InvMaxCount == inv); }
            else assert(!_finite(value->InvMaxCount) && value->InvMaxCount > 0);
            assert(value->FrameLastStarted == 0 && value->FrameLastRecharged == 0);
            assert(value->GetType() == REACTION_FREQUENCY_CONTROLLED_COUNT);

#ifndef FABLE_TEST_FREQUENCY_REAL_VIRTUALS
            assert(value->CReactionFrequencyTraits_ControlledCount::CalculateWeight(0) == 0);
            value->CReactionFrequencyTraits_ControlledCount::LogReaction(*reinterpret_cast<CThingAICreature*>(storage), false);
            value->CReactionFrequencyTraits_ControlledCount::TransferBinaryIn(*reinterpret_cast<CMemoryDataInputStream*>(storage));
            value->CReactionFrequencyTraits_ControlledCount::TransferBinaryOut(*reinterpret_cast<CDataOutputStream*>(storage));
            assert(value->CReactionFrequencyTraits_ControlledCount::GetType() == REACTION_FREQUENCY_CONTROLLED_COUNT);
#endif
            ++cases;
        }
    }
    printf("006fee20_TEST PASS %u count, rate, repeat and recharge cases\n", cases);
    return 0;
}
