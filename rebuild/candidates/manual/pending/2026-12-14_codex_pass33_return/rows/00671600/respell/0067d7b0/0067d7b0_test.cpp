#define FABLE_TEST_LINK_SUBJECT
#include <cassert>
#include <cstdio>
#include <cstring>
#include <new>
#include "engine/CEngineGraphic.h"
class CMemoryDataInputStream;class CDataOutputStream;
template<class T>class CPersistTraits;
template<> class CPersistTraits<CEngineGraphic> {public:
    CEngineGraphic DefaultVal;
    CPersistTraits();
    void TransferBinaryIn(CMemoryDataInputStream&,CEngineGraphic&);
    void TransferBinaryOut(CDataOutputStream&,const CEngineGraphic&);
};
int main(){
  for(unsigned sample=0;sample<4096;++sample){
    unsigned char bytes[sizeof(CPersistTraits<CEngineGraphic>)+2];memset(bytes,sample&255,sizeof bytes);
    CPersistTraits<CEngineGraphic>* t=new(bytes+1) CPersistTraits<CEngineGraphic>();
    assert(bytes[0]==(sample&255) && bytes[sizeof(bytes)-1]==(sample&255));
    assert(t->DefaultVal.BankIndex==0 && t->DefaultVal.AnimStep==0.0f && t->DefaultVal.RenderSizeX==1.0f &&
           !t->DefaultVal.AdditiveAlpha && t->DefaultVal.Type==0);
  }
  puts("0067d7b0_TEST PASS 4096 default graphic traits with canaries");
}
