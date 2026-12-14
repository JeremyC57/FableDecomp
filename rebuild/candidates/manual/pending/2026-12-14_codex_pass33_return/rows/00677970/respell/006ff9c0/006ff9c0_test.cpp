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
        object.FrameHappened=(seed>>4)*1111;
        frame=object.FrameHappened+int(seed%64)-16;
        object.MinWait=float((seed>>8)%9);
        object.WaitRange=float((seed%23)+1)*.75f;
        memcpy(before,storage,sizeof(storage));
        unsigned long elapsed=(unsigned long)frame-object.FrameHappened;
        double raw=(double(float(elapsed))-object.MinWait)/object.WaitRange;
        float expected = raw<0?0.0f:raw>1?1.0f:float(raw);
        float actual=object.CReactionFrequencyTraits_LinearTime::CalculateWeight(0);
        assert(actual==expected && CWorld::GetFrame()==frame && !memcmp(before,storage,sizeof(storage)));
        ++cases;
    }
    printf("006ff9c0_TEST PASS %u weight slot cases\n",cases);
    return 0;
}
