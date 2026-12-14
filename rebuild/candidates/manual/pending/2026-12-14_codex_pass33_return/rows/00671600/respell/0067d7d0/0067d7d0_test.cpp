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
inline CPersistTraits<CEngineGraphic>::CPersistTraits() {}
class CDataOutputStream {public:void WriteSLONG(long);void WriteULONG(unsigned long);void WriteFloat(float);void WriteEBOOL(bool);};
static CDataOutputStream output;static unsigned char buffer[17];static unsigned cursor;
static void append(const void* value,unsigned n){assert(cursor+n<=17);memcpy(buffer+cursor,value,n);cursor+=n;}
inline void CDataOutputStream::WriteSLONG(long v){assert(this==&output);append(&v,4);}
inline void CDataOutputStream::WriteULONG(unsigned long v){assert(this==&output);append(&v,4);}
inline void CDataOutputStream::WriteFloat(float v){assert(this==&output);append(&v,4);}
inline void CDataOutputStream::WriteEBOOL(bool v){assert(this==&output);append(&v,1);}
int main(){
  output.WriteSLONG(-2);output.WriteULONG(3);output.WriteFloat(4);output.WriteEBOOL(false);assert(cursor==13);
  for(unsigned s=0;s<8192;++s){CEngineGraphic v;v.BankIndex=s*73u;v.AnimStep=(float)s/17;v.RenderSizeX=(float)(8193-s)/7;v.Type=(unsigned char)(s*31);v.AdditiveAlpha=(s&1)!=0;
    unsigned char expected[17];long t=v.Type;memcpy(expected,&t,4);memcpy(expected+4,&v.BankIndex,4);memcpy(expected+8,&v.AnimStep,4);memcpy(expected+12,&v.RenderSizeX,4);expected[16]=v.AdditiveAlpha;
    CPersistTraits<CEngineGraphic> traits;
    cursor=0;traits.TransferBinaryOut(output,v);assert(cursor==17 && !memcmp(buffer,expected,17));}
  puts("0067d7d0_TEST PASS 8192 binary graphic writes");}
