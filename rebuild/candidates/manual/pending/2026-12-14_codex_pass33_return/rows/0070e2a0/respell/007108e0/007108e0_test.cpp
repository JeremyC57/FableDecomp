#define FABLE_TEST_LINK_SUBJECT
#include <assert.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
class C3DAnimationState;
class C3DAnimationStateBase {public:enum EType {transition=2};};
static unsigned deaths,freed,baseCalls;
static void* current;
class C3DAnimationTransitionState {public:
    virtual ~C3DAnimationTransitionState();virtual C3DAnimationStateBase::EType GetType()const;
    virtual const C3DAnimationState& FindFirstAnimation()const;virtual const C3DAnimationState& FindDominantAnimation()const;virtual void Validate();};
inline C3DAnimationTransitionState::~C3DAnimationTransitionState(){assert(this==current);++deaths;}
inline C3DAnimationStateBase::EType C3DAnimationTransitionState::GetType()const{return C3DAnimationStateBase::transition;}
inline const C3DAnimationState& C3DAnimationTransitionState::FindFirstAnimation()const{abort();return *reinterpret_cast<const C3DAnimationState*>(this);}
inline const C3DAnimationState& C3DAnimationTransitionState::FindDominantAnimation()const{abort();return *reinterpret_cast<const C3DAnimationState*>(this);}
inline void C3DAnimationTransitionState::Validate(){abort();}
class CBaseClass {public:CBaseClass();virtual ~CBaseClass();};
inline CBaseClass::CBaseClass(){} inline CBaseClass::~CBaseClass(){}
class CIVCountedPointeeBase {public:virtual ~CIVCountedPointeeBase(){}virtual void Delete()const; unsigned long IVRefCount;};
inline void CIVCountedPointeeBase::Delete()const{++baseCalls;}
void operator delete(void* p){if(p==current)++freed;free(p);}
namespace std {template<class T,class U>void _Construct(T*,const U&);}
struct Receiver {void* scalar(unsigned);};
typedef void* (Receiver::*Scalar)(unsigned);
int main(){ { CBaseClass base; }
CIVCountedPointeeBase fixtureBase; fixtureBase.CIVCountedPointeeBase::Delete(); assert(baseCalls==1);
    unsigned scratch[5]={0}; current=scratch; reinterpret_cast<C3DAnimationTransitionState*>(scratch)->C3DAnimationTransitionState::~C3DAnimationTransitionState(); assert(deaths==1);
    unsigned before[5]={0,1,0,0,0};for(unsigned i=0;i<8192;++i){
    unsigned flags=(i*29)^0x83820310u;unsigned obj[5];current=(flags&1)?malloc(sizeof(obj)):obj;memset(current,0,sizeof(obj));
    before[4]=i;deaths=freed=baseCalls=0;
    std::_Construct(reinterpret_cast<C3DAnimationTransitionState*>(current),*reinterpret_cast<const C3DAnimationTransitionState*>(before));
    assert(reinterpret_cast<unsigned*>(current)[4]==i);Scalar entry;memcpy(&entry,*reinterpret_cast<void***>(current),sizeof(entry));
    assert((reinterpret_cast<Receiver*>(current)->*entry)(flags)==current&&deaths==1&&freed==(flags&1)&&!baseCalls);current=0;
}
printf("8192 native scalar deleting destructor flag and allocation cases\n007108e0_TEST PASS\n");return 0;}
