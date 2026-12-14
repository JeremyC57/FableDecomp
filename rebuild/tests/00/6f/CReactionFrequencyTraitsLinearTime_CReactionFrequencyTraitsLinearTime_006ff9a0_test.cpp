#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_REACTIONFREQUENCYTRAITS_CLASS_CHAIN_PASS24
#define FABLE_RETAIL_OPINION_STRENGTH_PASS26
#include "engine/CReactionFrequencyTraits_LinearTime.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <new>
#include <float.h>

#ifndef FABLE_TEST_FREQUENCY_REAL_VIRTUALS
inline float CReactionFrequencyTraits_LinearTime::CalculateWeight(const CThingAICreature*) { return 0; }
inline void CReactionFrequencyTraits_LinearTime::LogReaction(const CThingAICreature&,bool) {}
inline EReactionFrequencyType CReactionFrequencyTraits_LinearTime::GetType() const { return REACTION_FREQUENCY_LINEAR_TIME; }
inline void CReactionFrequencyTraits_LinearTime::TransferBinaryIn(CMemoryDataInputStream&) {}
inline void CReactionFrequencyTraits_LinearTime::TransferBinaryOut(CDataOutputStream&) const {}
#endif

int main() {
    unsigned cases = 0;
    for (int lo = -64; lo <= 64; ++lo) {
        for (int hi = -64; hi <= 64; ++hi) {
            unsigned long storage[sizeof(CReactionFrequencyTraits_LinearTime)/4];
            memset(storage, 0xa5, sizeof(storage));
            float first = lo * .625f, last = hi * 1.25f;
            CReactionFrequencyTraits_LinearTime* value =
                new (storage) CReactionFrequencyTraits_LinearTime(first, last);
            assert(value->MinWait == first && value->WaitRange == last - first);
            assert(value->FrameHappened == 0xa5a5a5a5UL);
            assert(value->GetType() == REACTION_FREQUENCY_LINEAR_TIME);

#ifndef FABLE_TEST_FREQUENCY_REAL_VIRTUALS
            assert(value->CReactionFrequencyTraits_LinearTime::CalculateWeight(0) == 0);
            value->CReactionFrequencyTraits_LinearTime::LogReaction(*reinterpret_cast<CThingAICreature*>(storage), false);
            value->CReactionFrequencyTraits_LinearTime::TransferBinaryIn(*reinterpret_cast<CMemoryDataInputStream*>(storage));
            value->CReactionFrequencyTraits_LinearTime::TransferBinaryOut(*reinterpret_cast<CDataOutputStream*>(storage));
            assert(value->CReactionFrequencyTraits_LinearTime::GetType() == REACTION_FREQUENCY_LINEAR_TIME);
#endif
            ++cases;
        }
    }
    printf("006ff9a0_TEST PASS %u wait ranges and untouched frame values\n", cases);
    return 0;
}
