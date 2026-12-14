#define FABLE_RETAIL_TARGET_FILTER_ENGAGED_PASS33
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_C3DVECTOR
#include "engine/NCreatureMode.h"
#include "engine/CThingFilter_IsThingAbleToBeEngagedInCombat.h"
#include <assert.h>
#include <stdio.h>
static unsigned long records[128][128];
static unsigned expectedSource,expectedThing;
static bool outcome;
static unsigned calls;

inline bool FABLE_FASTCALL NCreatureMode::IsAbleToBeEngagedInCombat(const CThing& target){
    assert(&target==reinterpret_cast<const CThing*>(records[expectedThing]));
    ++calls;
    return outcome;
}
template<class T> static void require(T callback){assert(callback!=0);}
int main(){
    require(&NCreatureMode::IsAbleToBeEngagedInCombat);
    for(unsigned n=0;n<8192;++n){
        expectedSource=n&63;
        expectedThing=(n>>6)&63;
        outcome=(n&4096)!=0;
        CThingFilter_IsThingAbleToBeEngagedInCombat filter;
        assert(filter(*reinterpret_cast<CThing*>(records[expectedThing]))==outcome);
        assert(calls==n+1);
    }
    puts("8192 cases 006a7580_TEST PASS");return 0;
}
