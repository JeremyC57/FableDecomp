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
class CDataInputStream {
public:void exerciseOverflow(unsigned char* out,long n){ReadWithSrcChunkOverflow(out,n);}
private:void ReadWithSrcChunkOverflow(unsigned char*,long);
};
class CMemoryDataInputStream{public:unsigned unused,position,length;unsigned char* next;unsigned capacity;long available;};
static unsigned char buffer[17];static CMemoryDataInputStream stream;static unsigned overflows;
inline void CDataInputStream::ReadWithSrcChunkOverflow(unsigned char* out,long n){assert((void*)this==(void*)&stream && stream.position+n<=17);
  memcpy(out,buffer+stream.position,n);stream.position+=n;stream.next=buffer+stream.position;stream.available=17-stream.position;++overflows;
}
int main(){
  unsigned char first;reinterpret_cast<CDataInputStream*>(&stream)->exerciseOverflow(&first,1);assert(overflows==1);
  for(unsigned s=0;s<8192;++s){long t=(long)(s*331);unsigned long i=s*73u;float step=(float)s/17,size=(float)(8193-s)/7;
    memcpy(buffer,&t,4);memcpy(buffer+4,&i,4);memcpy(buffer+8,&step,4);memcpy(buffer+12,&size,4);buffer[16]=(unsigned char)(s%3?0:189);
    stream.position=0;stream.next=buffer;stream.length=stream.capacity=17;stream.available=s%18;overflows=0;
    CPersistTraits<CEngineGraphic> traits;
    CEngineGraphic value;traits.TransferBinaryIn(stream,value);
    assert(stream.position==17 && overflows==(s%18==17?0:1) && value.BankIndex==i && value.AnimStep==step && value.RenderSizeX==size && value.Type==(unsigned char)t && value.AdditiveAlpha==(buffer[16]!=0));}
  puts("0067d830_TEST PASS 8192 binary graphic reads with chunk boundaries");}
