#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <string.h>
class C3DAnimationState {};
class C3DAnimationTransitionState {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual const C3DAnimationState& FindDominantAnimation() const;
    virtual void Validate();
};
static unsigned firstHits,dominantHits,validation[4],nextValidation;
class Endpoint {
public:
    virtual void Reserved0(){}
    virtual void Reserved1(){}
    virtual void Reserved2(){}
    virtual const C3DAnimationState& First(){++firstHits;return first;}
    virtual const C3DAnimationState& Dominant(){++dominantHits;return dominant;}
    virtual void Validate(){if(nextValidation<4)validation[nextValidation++]=identity;}
    unsigned identity;
    C3DAnimationState first,dominant;
};
struct Transition {unsigned long table,refs;Endpoint* start;Endpoint* end;float progress;};
int main(){
    Endpoint endpoints[3];for(unsigned k=0;k<3;++k)endpoints[k].identity=10+k;
    unsigned cases=0;
    for(int i=-128;i<=128;++i)for(unsigned left=0;left<3;++left)for(unsigned right=0;right<3;++right){
        Transition raw={0,19,endpoints+left,endpoints+right,float(i)/128.0f},before=raw;
        firstHits=dominantHits=nextValidation=0;
        C3DAnimationTransitionState* p=reinterpret_cast<C3DAnimationTransitionState*>(&raw);
        const C3DAnimationState& found=p->C3DAnimationTransitionState::FindDominantAnimation();
        if(&found!=&(raw.progress<=0.5f?raw.start:raw.end)->first||firstHits!=1||dominantHits||nextValidation)return 1;
        if(memcmp(&before,&raw,sizeof(raw)))return 1;++cases;
    }
    printf("00710540_TEST PASS %u animation endpoint dispatches\n",cases);return 0;
}
