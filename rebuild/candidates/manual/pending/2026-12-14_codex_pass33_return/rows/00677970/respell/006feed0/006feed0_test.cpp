#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_REACTIONFREQUENCYTRAITS_CLASS_CHAIN_PASS24
#define FABLE_RETAIL_OPINION_STRENGTH_PASS26
#include "engine/CReactionFrequencyTraits_ControlledCount.h"
#include "engine/CWorld.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static long frame;
inline long __fastcall CWorld::GetFrame() { return frame; }
int main() {
    unsigned cases=0;
    for (unsigned seed=0;seed<4096;++seed) {
        unsigned long storage[sizeof(CReactionFrequencyTraits_ControlledCount)/4], before[sizeof(CReactionFrequencyTraits_ControlledCount)/4];
        for(unsigned i=0;i<sizeof(storage)/sizeof(storage[0]);++i)
            storage[i]=seed*2053+i*101;
        CReactionFrequencyTraits_ControlledCount& object=*reinterpret_cast<CReactionFrequencyTraits_ControlledCount*>(storage);
        unsigned long actor[4]={seed,0,0,0};
        const CThingAICreature& creature=*reinterpret_cast<const CThingAICreature*>(actor);
        bool started=(seed&1)!=0;
        frame=long(seed*888777u);assert(CWorld::GetFrame()==frame);
        object.PLastReactionCreature=0;
        object.InRisingPhase=(seed&2)!=0;
        object.MaxCount=float((seed>>4)%13);
        object.CurrentAvailableCount=float(int((seed>>2)%16)-2)*.75f;
        float expect=object.CurrentAvailableCount;
        bool rising=object.InRisingPhase;
        unsigned long recharged=object.FrameLastRecharged;
        memcpy(before,storage,sizeof(storage));
        object.CReactionFrequencyTraits_ControlledCount::LogReaction(creature,started);
        if(!started) assert(!memcmp(before,storage,sizeof(storage)));
        else {
            expect-=1.0f;
            if(expect>object.MaxCount) expect=object.MaxCount;
            if(expect<=0) { rising=true;recharged=frame; }
            assert(object.PLastReactionCreature==&creature && object.FrameLastStarted==(unsigned long)frame);
            assert(object.CurrentAvailableCount==expect && object.InRisingPhase==rising);
            assert(object.FrameLastRecharged==recharged);
        }
        ++cases;
    }
    printf("006feed0_TEST PASS %u log slot cases\n",cases);
    return 0;
}
