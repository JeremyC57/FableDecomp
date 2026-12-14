#define FABLE_TEST_LINK_SUBJECT
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
class C3DAnimationTransitionState {public: virtual ~C3DAnimationTransitionState();};
class CBaseClass {public:CBaseClass();virtual ~CBaseClass();};
inline CBaseClass::CBaseClass(){}
inline CBaseClass::~CBaseClass(){}
class CIVCountedPointeeBase {public:virtual ~CIVCountedPointeeBase(){} virtual void Delete()const; unsigned long IVRefCount;};
static unsigned baseCalls;
inline void CIVCountedPointeeBase::Delete()const{++baseCalls;}
static unsigned order[2],count;
struct Child {virtual void destructor(){} virtual void release(){assert(!refs&&count<2);order[count++]=id;}
unsigned refs,id;};
int main(){ { CBaseClass base; }
 CIVCountedPointeeBase counted; counted.CIVCountedPointeeBase::Delete(); assert(baseCalls==1);
    unsigned obj[5];Child children[2];children[0].id=1;children[1].id=2;
    unsigned finalTable=0;
    for(unsigned n=0;n<8192;++n){
        Child* first=(n&1)?children:0;Child* second=(n&2)?children+((n&4)!=0):0;
        unsigned firstUses=unsigned(first==children)+unsigned(second==children),secondUses=unsigned(second==children+1);
        children[0].refs=firstUses+((n&8)?3:0);children[1].refs=secondUses+((n&16)?5:0);
        unsigned expect[2],events=0;
        if(second&&second!=first&&second->refs==1)expect[events++]=second->id;
        if(first&&first->refs==1u+unsigned(first==second))expect[events++]=first->id;
        obj[0]=0;obj[1]=123;obj[2]=reinterpret_cast<unsigned>(first);obj[3]=reinterpret_cast<unsigned>(second);obj[4]=0x3f000000u;
        count=0;baseCalls=0;reinterpret_cast<C3DAnimationTransitionState*>(obj)->C3DAnimationTransitionState::~C3DAnimationTransitionState();
        assert(count==events&&children[0].refs==((n&8)?3u:0u)&&children[1].refs==((n&16)?5u:0u));for(unsigned i=0;i<count;++i)assert(order[i]==expect[i]);
        assert(obj[0]&&(!finalTable||obj[0]==finalTable)&&obj[1]==123&&obj[4]==0x3f000000u);finalTable=obj[0];
        reinterpret_cast<CIVCountedPointeeBase*>(obj)->Delete();assert(baseCalls==1);
    }
    printf("8192 native transition destruction, aliased endpoints and release ordering cases\n00710900_TEST PASS\n");return 0;
}
