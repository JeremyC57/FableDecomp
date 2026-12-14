#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_REACTIONFREQUENCYTRAITS_CLASS_CHAIN_PASS24
#define FABLE_RETAIL_OPINION_STRENGTH_PASS26
#include "engine/CReactionFrequencyTraits_PeriodicFrequency.h"
#include "engine/CMainGameComponent.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <new>
#include <float.h>

#ifndef FABLE_TEST_FREQUENCY_REAL_VIRTUALS
inline float CReactionFrequencyTraits_PeriodicFrequency::CalculateWeight(const CThingAICreature*) { return 0; }
inline void CReactionFrequencyTraits_PeriodicFrequency::LogReaction(const CThingAICreature&,bool) {}
inline EReactionFrequencyType CReactionFrequencyTraits_PeriodicFrequency::GetType() const { return REACTION_FREQUENCY_PERIODIC; }
inline void CReactionFrequencyTraits_PeriodicFrequency::TransferBinaryIn(CMemoryDataInputStream&) {}
inline void CReactionFrequencyTraits_PeriodicFrequency::TransferBinaryOut(CDataOutputStream&) const {}
#endif

long CMainGameComponent::ConstantFPS = 30;
class TestFrameRate : public CMainGameComponent {
public:
    static void Set(long rate) { ConstantFPS = rate; }
};
int main() {
    unsigned cases = 0;
    const float rates[] = {0, .25f, .75f, 1, 10, 90, 600};
    for (long fps=1; fps<91; fps+=4) {
        TestFrameRate::Set(fps);
        for (unsigned r=0; r<7; ++r)
        for (unsigned h=0; h<7; ++h)
        for (unsigned a=0; a<13; ++a)
        for (unsigned b=0; b<8; ++b) {
            const float ramp = a*.125f, cutoff = b*.625f;
            unsigned long storage[sizeof(CReactionFrequencyTraits_PeriodicFrequency)/4];
            memset(storage,0xa5,sizeof(storage));
            CReactionFrequencyTraits_PeriodicFrequency* value = new (storage)
                CReactionFrequencyTraits_PeriodicFrequency(ramp,cutoff,rates[r],rates[h]);
            assert(value->LowFreqPerMin == rates[r] && value->HighLowFreqInterval == rates[h]-rates[r]);
            assert(value->FramesPerMinute == fps*60 && value->LastCutoffFrame == 0);
            assert(value->RampUpTimeFrames == (unsigned long)(double(fps)*ramp));
            assert(value->CutoffIntervalFrames == (unsigned long)(double(fps)*(double(ramp)+cutoff)));
            assert(value->LastHappenedFrame == 0xa5a5a5a5UL);
            assert(value->GetType() == REACTION_FREQUENCY_PERIODIC);
#ifndef FABLE_TEST_FREQUENCY_REAL_VIRTUALS
            assert(value->CReactionFrequencyTraits_PeriodicFrequency::CalculateWeight(0) == 0);
            value->CReactionFrequencyTraits_PeriodicFrequency::LogReaction(*reinterpret_cast<CThingAICreature*>(storage), false);
            value->CReactionFrequencyTraits_PeriodicFrequency::TransferBinaryIn(*reinterpret_cast<CMemoryDataInputStream*>(storage));
            value->CReactionFrequencyTraits_PeriodicFrequency::TransferBinaryOut(*reinterpret_cast<CDataOutputStream*>(storage));
            assert(value->CReactionFrequencyTraits_PeriodicFrequency::GetType() == REACTION_FREQUENCY_PERIODIC);
#endif
            ++cases;
        }
    }
    printf("006fed30_TEST PASS %u periodic rate, frame threshold and untouched frame cases\n",cases);
    return 0;
}
