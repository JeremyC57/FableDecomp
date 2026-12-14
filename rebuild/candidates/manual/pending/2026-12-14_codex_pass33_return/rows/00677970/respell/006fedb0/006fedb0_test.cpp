#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_REACTIONFREQUENCYTRAITS_CLASS_CHAIN_PASS24
#define FABLE_RETAIL_OPINION_STRENGTH_PASS26
#include "engine/CReactionFrequencyTraits_PeriodicFrequency.h"
#include "engine/CWorld.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static long frame;
inline long __fastcall CWorld::GetFrame() { return frame; }
int main() {
    unsigned cases=0;
    for (unsigned seed=0;seed<4096;++seed) {
        unsigned long storage[sizeof(CReactionFrequencyTraits_PeriodicFrequency)/4], before[sizeof(CReactionFrequencyTraits_PeriodicFrequency)/4];
        for(unsigned i=0;i<sizeof(storage)/sizeof(storage[0]);++i)
            storage[i]=seed*2053+i*101;
        CReactionFrequencyTraits_PeriodicFrequency& object=*reinterpret_cast<CReactionFrequencyTraits_PeriodicFrequency*>(storage);
        unsigned long actor[4]={seed,0,0,0};
        const CThingAICreature& creature=*reinterpret_cast<const CThingAICreature*>(actor);
        bool started=(seed&1)!=0;
        frame=long(seed*888777u);assert(CWorld::GetFrame()==frame);
        memcpy(before,storage,sizeof(storage));
        object.CReactionFrequencyTraits_PeriodicFrequency::LogReaction(creature,started);
        if(started) before[7]=frame;
        assert(!memcmp(before,storage,sizeof(storage)));
        ++cases;
    }
    printf("006fedb0_TEST PASS %u log slot cases\n",cases);
    return 0;
}
