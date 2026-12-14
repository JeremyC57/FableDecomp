// Behaviour test for 0x00451E11 CPersistContext::Transfer<CEngineGraphic>(CEngineGraphic&) (NF415: linked): links the row object (the
// specialisation is declared here, not defined) and defines its callees under the row's spellings. Checks the CheckCRC key is
// retail's pooled "" (0x0122D70E), then the mode switch (2: load through +0x24, 3: save through +0x28, else nothing).
//
// Test taken from the Codex pass 33 unit rows/00671600/respell/00451e11: the landed test does not link or pass against the respelt object. The comments above are the landed test's.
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
class CMemoryDataInputStream {};class CDataOutputStream {};
class CPersistContext {public:
  unsigned char Prefix[24];int Mode;unsigned char gap[8];CMemoryDataInputStream* input;CDataOutputStream* output;
  template<class T>void Transfer(T&);
  void checkFixtureName(){CheckCRC("");}
protected:void CheckCRC(const char*);
};
static CMemoryDataInputStream input;static CDataOutputStream output;static unsigned checks,constructed,reads,writes;
static CEngineGraphic* expected;static CPersistContext* context;
inline void CPersistContext::CheckCRC(const char* name){assert(this==context && name && !*name);++checks;}
inline CPersistTraits<CEngineGraphic>::CPersistTraits(){++constructed;DefaultVal.RenderSizeX=1;}
inline void CPersistTraits<CEngineGraphic>::TransferBinaryIn(CMemoryDataInputStream& stream,CEngineGraphic& value){
  assert(&stream==&input && &value==expected && DefaultVal.RenderSizeX==1);++reads;value.BankIndex+=13;
}
inline void CPersistTraits<CEngineGraphic>::TransferBinaryOut(CDataOutputStream& stream,const CEngineGraphic& value){
  assert(&stream==&output && &value==expected && DefaultVal.RenderSizeX==1);++writes;
}
int main(){
  CPersistContext p;context=&p;p.input=&input;p.output=&output;
  CEngineGraphic value;expected=&value;
  CPersistTraits<CEngineGraphic> original;value.BankIndex=3;original.TransferBinaryIn(input,value);original.TransferBinaryOut(output,value);p.checkFixtureName();assert(checks==1 && reads==1 && writes==1 && value.BankIndex==16);
  for(unsigned s=0;s<8192;++s){checks=constructed=reads=writes=0;p.Mode=s%5;value.BankIndex=s;
    p.Transfer(value);assert(checks==1 && constructed==1 && reads==unsigned(p.Mode==2) && writes==unsigned(p.Mode==3));
    assert(value.BankIndex==s+13*unsigned(p.Mode==2));}
  puts("00451e11_TEST PASS 8192 graphic transfer contexts");
}
