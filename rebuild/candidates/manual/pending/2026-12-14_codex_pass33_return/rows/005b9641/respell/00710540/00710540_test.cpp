#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_C3DANIMATIONTRANSITIONSTATE
#include "engine/C3DAnimationTransitionState.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
struct Child {unsigned* vtable;const C3DAnimationState* result;};
static Child children[2];
static unsigned hits[2],dispatched;
static unsigned slots[6];
struct FirstAnimation {
    virtual const C3DAnimationState& get() const {
        unsigned i=(this==reinterpret_cast<const FirstAnimation*>(&children[1]));
        assert(this==reinterpret_cast<const FirstAnimation*>(&children[i]));++hits[i];return *children[i].result;
    }
    virtual const C3DAnimationState& dominant() const {++dispatched;return *children[0].result;}
};
int main() {
 FirstAnimation method;unsigned* table=*reinterpret_cast<unsigned**>(&method);slots[3]=table[0];slots[4]=table[1];
 unsigned backing[2][8]={{0}},state[5]={0};float values[]={-1.f,0.f,.25f,.5f,.75f,1.f,2.f};
 for(unsigned i=0;i<2;++i){children[i].vtable=slots;children[i].result=reinterpret_cast<C3DAnimationState*>(backing[i]);}
 for(unsigned j=0;j<8192;++j){
     unsigned first=(j>>3)&1;float t=values[j%7];unsigned k=(t<=.5f)?first:1-first;
     state[2]=reinterpret_cast<unsigned>(&children[first]);state[3]=reinterpret_cast<unsigned>(&children[1-first]);memcpy(state+4,&t,4);
     hits[0]=hits[1]=0;
     const C3DAnimationTransitionState* receiver=reinterpret_cast<C3DAnimationTransitionState*>(state);
     assert(&receiver->C3DAnimationTransitionState::FindDominantAnimation()==children[k].result);
     assert(hits[k]==1 && hits[1-k]==0 && !dispatched);
 }
 puts("00710540_TEST PASS 8192 time boundaries and first-animation virtual slots");
}
