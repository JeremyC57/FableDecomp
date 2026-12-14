#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_REACTIONFREQUENCYTRAITS_CLASS_CHAIN_PASS24
#define FABLE_RETAIL_OPINION_STRENGTH_PASS26
#include "engine/CReactionFrequencyTraits_LinearTime.h"
#include "engine/CWorld.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static long frame;
inline long __fastcall CWorld::GetFrame() { return frame; }
int main() {
    unsigned cases=0;
    for (unsigned seed=0;seed<4096;++seed) {
        unsigned long storage[sizeof(CReactionFrequencyTraits_LinearTime)/4], before[sizeof(CReactionFrequencyTraits_LinearTime)/4];
        for(unsigned i=0;i<sizeof(storage)/sizeof(storage[0]);++i)
            storage[i]=seed*2053+i*101;
        CReactionFrequencyTraits_LinearTime& object=*reinterpret_cast<CReactionFrequencyTraits_LinearTime*>(storage);
        unsigned long actor[4]={seed,0,0,0};
        const CThingAICreature& creature=*reinterpret_cast<const CThingAICreature*>(actor);
        bool started=(seed&1)!=0;
        frame=long(seed*888777u);assert(CWorld::GetFrame()==frame);
        memcpy(before,storage,sizeof(storage));
        object.CReactionFrequencyTraits_LinearTime::LogReaction(creature,started);
        assert(object.FrameHappened==(unsigned long)frame);
        before[3]=frame; assert(!memcmp(before,storage,sizeof(storage)));
        ++cases;
    }
    printf("006fecf0_TEST PASS %u log slot cases\n",cases);
    return 0;
}
