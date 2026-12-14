#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_REACTIONFREQUENCYTRAITS_CLASS_CHAIN_PASS24
#define FABLE_RETAIL_OPINION_STRENGTH_PASS26
#include "engine/CReactionFrequencyTraits_ControlledCount.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main() {
    unsigned cases=0;
    for (unsigned seed=0;seed<4096;++seed) {
        unsigned long storage[sizeof(CReactionFrequencyTraits_ControlledCount)/4], before[sizeof(CReactionFrequencyTraits_ControlledCount)/4];
        for(unsigned i=0;i<sizeof(storage)/sizeof(storage[0]);++i)
            storage[i]=seed*2053+i*101;
        CReactionFrequencyTraits_ControlledCount& object=*reinterpret_cast<CReactionFrequencyTraits_ControlledCount*>(storage);
        memcpy(before,storage,sizeof(storage));
        assert(object.CReactionFrequencyTraits_ControlledCount::GetType()==REACTION_FREQUENCY_CONTROLLED_COUNT);
        assert(!memcmp(before,storage,sizeof(storage)));
        ++cases;
    }
    printf("00701a40_TEST PASS %u type slot cases\n",cases);
    return 0;
}
