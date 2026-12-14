#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <new>
class C3DAnimationState;
class CIVCountedPointeeBase {public:virtual ~CIVCountedPointeeBase(){} virtual void Delete()const{} unsigned refs;};
class C3DAnimationStateBase:public CIVCountedPointeeBase {
public:
    enum EType {state,alpha,transition};
    virtual EType GetType()const{return state;}
    virtual const C3DAnimationState& FindFirstAnimation()const{return *reinterpret_cast<const C3DAnimationState*>(this);}
    virtual const C3DAnimationState& FindDominantAnimation()const{return *reinterpret_cast<const C3DAnimationState*>(this);}
    virtual void Validate(){}
};
class C3DAnimationState:public C3DAnimationStateBase {
public:
    virtual EType GetType()const{return state;}
    virtual const C3DAnimationState& FindFirstAnimation()const{return *this;}
    virtual const C3DAnimationState& FindDominantAnimation()const{return *this;}
    virtual void Validate(){}
    unsigned index;float time;
};
class C3DAnimationStateAlpha:public C3DAnimationState {
public:virtual EType GetType()const{return alpha;}virtual void Validate(){} float weight;
};
class CBaseClass {public:CBaseClass(){} virtual ~CBaseClass(){}};
static void* watched;static unsigned freed;
void operator delete(void* p){if(p==watched)++freed;else free(p);}
class Receiver {};typedef void* (Receiver::*Scalar)(unsigned);
int main(){
  CBaseClass root;CIVCountedPointeeBase base;C3DAnimationState state;C3DAnimationStateAlpha alpha;
  if(state.GetType()!=C3DAnimationStateBase::state||alpha.GetType()!=C3DAnimationStateBase::alpha)return 1;
  for(unsigned i=0;i<8192;++i){
     unsigned long raw[10],prior[10];watched=raw;new(raw) C3DAnimationStateAlpha;
     for(unsigned j=1;j<10;++j)raw[j]=j*0x6d128991^i;
     memcpy(prior,raw,sizeof(raw));freed=0;
     unsigned flags=i*29^0x83820310u;
     Scalar entry;memcpy(&entry,*reinterpret_cast<void***>(raw),sizeof(entry));
     if((reinterpret_cast<Receiver*>(raw)->*entry)(flags)!=raw||freed!=(flags&1)||
        raw[0]!=*reinterpret_cast<unsigned long*>(&base)||memcmp(raw+1,prior+1,sizeof(raw)-4))return 1;
  }
  watched=0;printf("0070fe30_TEST PASS 8192 native deleting destructor dispatches\n");return 0;
}
