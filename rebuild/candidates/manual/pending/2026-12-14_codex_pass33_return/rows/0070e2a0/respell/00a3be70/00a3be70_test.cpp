#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <new>
#include <string.h>
class C3DAnimationState;
class C3DAnimationStateBase {public:enum EType {transition=2};};
template<class T>class CIVCountedPointer {public:T* value;};
class C3DAnimationTransitionState {
public:
    C3DAnimationTransitionState(const CIVCountedPointer<C3DAnimationStateBase>&,const CIVCountedPointer<C3DAnimationStateBase>&,float);
    virtual ~C3DAnimationTransitionState();virtual C3DAnimationStateBase::EType GetType()const;
    virtual const C3DAnimationState& FindFirstAnimation()const;virtual const C3DAnimationState& FindDominantAnimation()const;virtual void Validate();unsigned rest[4];
};
inline C3DAnimationTransitionState::~C3DAnimationTransitionState(){}
inline C3DAnimationStateBase::EType C3DAnimationTransitionState::GetType()const{return C3DAnimationStateBase::transition;}
inline const C3DAnimationState& C3DAnimationTransitionState::FindFirstAnimation()const{abort();return *reinterpret_cast<const C3DAnimationState*>(this);}
inline const C3DAnimationState& C3DAnimationTransitionState::FindDominantAnimation()const{abort();return *reinterpret_cast<const C3DAnimationState*>(this);}
inline void C3DAnimationTransitionState::Validate(){abort();}
class CBaseClass {public:CBaseClass();virtual ~CBaseClass();};
inline CBaseClass::CBaseClass(){} inline CBaseClass::~CBaseClass(){}
class CIVCountedPointeeBase {public:virtual ~CIVCountedPointeeBase(){}virtual void Delete()const; unsigned long IVRefCount;};
static unsigned deleteChecks;
inline void CIVCountedPointeeBase::Delete()const{++deleteChecks;}
int main(){ { CBaseClass base; }
CIVCountedPointeeBase fixtureBase; fixtureBase.CIVCountedPointeeBase::Delete(); assert(deleteChecks==1);
    unsigned scratch[5]={0}; reinterpret_cast<C3DAnimationTransitionState*>(scratch)->C3DAnimationTransitionState::~C3DAnimationTransitionState();
    unsigned nodes[2][2]={{0,0},{0,0}},table=0,bits=0;
    for(unsigned i=0;i<8192;++i){nodes[0][1]=11;nodes[1][1]=19;bits=1664525*bits+1013904223;
        CIVCountedPointer<C3DAnimationStateBase> first,last;
        first.value=i&1?reinterpret_cast<C3DAnimationStateBase*>(nodes):0;last.value=i&2?reinterpret_cast<C3DAnimationStateBase*>(nodes+((i&4)!=0)):0;
        float progress;memcpy(&progress,&bits,sizeof(bits));unsigned object[5];memset(object,0xA5,sizeof(object));
        C3DAnimationTransitionState* x=new(object) C3DAnimationTransitionState(first,last,progress);
        assert(reinterpret_cast<void*>(x)==object&&object[1]==1&&object[2]==reinterpret_cast<unsigned>(first.value)&&object[3]==reinterpret_cast<unsigned>(last.value)&&object[4]==bits);
        assert(object[0]&&(!table||object[0]==table));table=object[0];assert(nodes[0][1]==11+unsigned(first.value!=0)+unsigned(last.value==reinterpret_cast<C3DAnimationStateBase*>(nodes)));
        assert(nodes[1][1]==19+unsigned(last.value==reinterpret_cast<C3DAnimationStateBase*>(nodes+1)));}
    printf("8192 native transition construction, endpoint ownership and progress payload cases\n00a3be70_TEST PASS\n");return 0;}
