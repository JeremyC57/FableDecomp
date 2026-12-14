#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
class C3DAnimationState;
static unsigned released,requests,failMask,live;
static unsigned pool[3][8];
void* operator new(size_t bytes) {
    if(!live)return malloc(bytes);
    if(requests==3||bytes>sizeof(pool[0]))abort();
    unsigned id=requests++;
    return (failMask&(1u<<id))?0:pool[id];
}
class CIVCountedPointeeBase {
public: virtual ~CIVCountedPointeeBase(){} virtual void Delete()const {++released;} unsigned refs;
};
class C3DAnimationStateBase:public CIVCountedPointeeBase {
public: enum EType { state, alpha, transition };
    virtual EType GetType()const=0;
    virtual const C3DAnimationState& FindFirstAnimation()const=0;
    virtual const C3DAnimationState& FindDominantAnimation()const=0;
    virtual void Validate()=0;
};
class C3DAnimationState:public C3DAnimationStateBase {
public:
    virtual EType GetType()const{return state;}
    virtual const C3DAnimationState& FindFirstAnimation()const{return *this;}
    virtual const C3DAnimationState& FindDominantAnimation()const{return *this;}
    virtual void Validate(){}
    unsigned index;float time;
};
template<class T> class CIVCountedPointer {
public: T* Object;
    CIVCountedPointer():Object(0){}
    CIVCountedPointer(const CIVCountedPointer& other):Object(other.Object){if(Object)++Object->refs;}
    ~CIVCountedPointer(){if(Object&&!--Object->refs)Object->Delete();}
};
class C3DAnimationTransitionState:public C3DAnimationStateBase {
public:
    C3DAnimationTransitionState(const CIVCountedPointer<C3DAnimationStateBase>& start,const CIVCountedPointer<C3DAnimationStateBase>& end,float progress);
#ifdef FABLE_TEST_NATIVE_TRANSITION_CTOR
    EType GetType()const; const C3DAnimationState& FindFirstAnimation()const;
    const C3DAnimationState& FindDominantAnimation()const;void Validate();
#else
    EType GetType()const{return transition;} const C3DAnimationState& FindFirstAnimation()const{return first->FindFirstAnimation();}
    const C3DAnimationState& FindDominantAnimation()const{return last->FindDominantAnimation();}
    void Validate(){}
#endif
    C3DAnimationStateBase *first,*last;float progress;
};
#ifndef FABLE_TEST_NATIVE_TRANSITION_CTOR
inline C3DAnimationTransitionState::C3DAnimationTransitionState(const CIVCountedPointer<C3DAnimationStateBase>& a,const CIVCountedPointer<C3DAnimationStateBase>& b,float fraction): first(a.Object),last(b.Object),progress(fraction){
    refs=1;if(first)++first->refs;if(last)++last->refs;
}
#endif
class CBaseClass {public:CBaseClass(){}virtual ~CBaseClass(){}};
class CAnimSet {public:CIVCountedPointer<C3DAnimationStateBase> GetStartMeshAnim()const;};
int main(){
    CBaseClass base; CIVCountedPointeeBase root; C3DAnimationState leaf;
    if(leaf.GetType()!=C3DAnimationStateBase::state)return 1;
    CIVCountedPointer<C3DAnimationStateBase> empty;
    C3DAnimationTransitionState warm(empty,empty,0.25f);
    if(warm.GetType()!=C3DAnimationStateBase::transition||warm.progress!=0.25f)return 1;
    unsigned storage[22],alpha[4];short ids[2];
    memset(storage,0,sizeof(storage));storage[1]=(unsigned)ids;storage[3]=(unsigned)(ids+2);
    storage[4]=(unsigned)alpha;storage[5]=storage[6]=(unsigned)(alpha+4);
    for(unsigned i=0;i<8192;++i){
        unsigned count=1+(i&1);failMask=(i>>1)&7;
        ids[0]=(short)(i*19u);ids[1]=(short)(65535u-i*11u);
        storage[2]=(unsigned)(ids+count);float times[2]={(float)i/16.0f,-(float)i/8.0f};
        memcpy(storage+7,times,sizeof(times));float weights[4]={0.25f,0.5f,(float)i/64.0f,1.0f-(float)i/128.0f};memcpy(alpha,weights,sizeof(alpha));
        requests=released=0;memset(pool,0xee,sizeof(pool));live=1;
        {
            CIVCountedPointer<C3DAnimationStateBase> got=reinterpret_cast<CAnimSet*>(storage)->GetStartMeshAnim();
            if(requests!=(count==1?1u:3u))return 2;
            C3DAnimationState* state[2]={0,0};
            for(unsigned k=0;k<count;++k){
                if(failMask&(1u<<k))continue;
                state[k]=reinterpret_cast<C3DAnimationState*>(pool[k]);
                if(state[k]->index!=(unsigned)(long)ids[k]||state[k]->time!=times[1])return 3;
            }
            if(count==1){if(got.Object!=state[0])return 4;}
            else if(failMask&4u){if(got.Object||released!=unsigned(state[0]!=0)+unsigned(state[1]!=0))return 5;}
            else{C3DAnimationTransitionState* trans=reinterpret_cast<C3DAnimationTransitionState*>(pool[2]);
                if(got.Object!=trans||trans->refs!=1||trans->first!=state[0]||trans->last!=state[1]||trans->progress!=weights[2+1])return 6;
                if((state[0]&&state[0]->refs!=1)||(state[1]&&state[1]->refs!=1))return 7;
            }
        }
        live=0;
    }
    puts("0070cad0_TEST PASS 8192 one- and two-state endpoints, allocation failures, signed indices, fractions and ownership cases");return 0;
}
