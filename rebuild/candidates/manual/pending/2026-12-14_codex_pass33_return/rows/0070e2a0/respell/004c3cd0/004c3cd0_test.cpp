#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <new>
#include <string.h>
class CBaseClass {public:CBaseClass(){} virtual ~CBaseClass(){}};
class Payload {
public:
    virtual ~Payload(){}
    virtual void Delete()const {++destroyed;}
    unsigned refs;mutable unsigned destroyed;
};
class C3DAnimationBlendState:public CBaseClass {
public: C3DAnimationBlendState():data(0){} virtual ~C3DAnimationBlendState(){}
    Payload* data;
};
class C3DAnimationInterpolator:public CBaseClass {
public:
    C3DAnimationBlendState first,last;
    virtual ~C3DAnimationInterpolator(){}
};
static void* watched;static unsigned frees,releaseAtFree,baseAtFree;
void operator delete(void* p) {
    if(p!=watched){free(p);return;}
    ++frees;unsigned* words=static_cast<unsigned*>(p);baseAtFree=words[0];releaseAtFree=words[1];
}
class Receiver {};typedef void* (Receiver::*Scalar)(unsigned);
int main(){
    C3DAnimationInterpolator check;
    CBaseClass base;
    C3DAnimationBlendState shape;
    for(unsigned i=0;i<16384;++i){
        unsigned words[4];watched=words;frees=baseAtFree=releaseAtFree=0;
        C3DAnimationBlendState* state=new(words) C3DAnimationBlendState;
        Payload held;held.refs=(i%7)+1;held.destroyed=0;
        if(i&2)state->data=&held;
        words[2]=i*97;words[3]=~words[2];
        Scalar fn;memcpy(&fn,*reinterpret_cast<void***>(state),sizeof(fn));
        unsigned flags=i*457u+8u;
        if((reinterpret_cast<Receiver*>(state)->*fn)(flags)!=state||frees!=(flags&1))return 1;
        if(held.refs!=i%7+1-((i&2)!=0)||held.destroyed!=unsigned((i&2)!=0&&i%7==0))return 2;
        if(words[0]!=*reinterpret_cast<unsigned*>(&base)||words[1]||words[2]!=i*97||words[3]!=~words[2])return 3;
        if(frees&&(baseAtFree!=words[0]||releaseAtFree))return 4;
    }
    watched=0;puts("004c3cd0_TEST PASS 16384 original scalar destructor calls including final releases and deletion order");return 0;
}
