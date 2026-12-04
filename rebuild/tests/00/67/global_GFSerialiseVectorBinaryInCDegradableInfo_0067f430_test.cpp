#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_GROUP_REMAP_PASS29
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CENGINEGRAPHIC_CTOR
#define FABLE_RETAIL_CPERSISTTRAITS_BINARYOUT_CONSTREF
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "engine/CDegradableInfo.h"
#include "engine/CPersistTraits.h"




#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static unsigned char buffer[2048];
static unsigned available,countBytes;
static void set(CDegradableInfo& v,unsigned i) {
    v.HealthPercentage=(float)i/4;
    v.EngineGraphic.BankIndex=i+17;
    v.EngineGraphic.AnimStep=-(float)i/2;
    v.EngineGraphic.RenderSizeX=(float)i*3;
    v.EngineGraphic.AdditiveAlpha=bool(i&2);
    v.EngineGraphic.Type=(unsigned char)i;
    v.SmashParticleEmitter=long(9*i)-87;
    v.BlocksNavigation=bool(i&1);
}
static bool same(const CDegradableInfo& a,const CDegradableInfo& b) {
    return a.HealthPercentage==b.HealthPercentage && a.EngineGraphic.BankIndex==b.EngineGraphic.BankIndex &&
        a.EngineGraphic.AnimStep==b.EngineGraphic.AnimStep && a.EngineGraphic.RenderSizeX==b.EngineGraphic.RenderSizeX &&
        a.EngineGraphic.AdditiveAlpha==b.EngineGraphic.AdditiveAlpha && a.EngineGraphic.Type==b.EngineGraphic.Type &&
        a.SmashParticleEmitter==b.SmashParticleEmitter && a.BlocksNavigation==b.BlocksNavigation;
}

static void pack(unsigned char*& p,const void* data,unsigned n) {
    memcpy(p,data,n);p+=n;
}
static void append(unsigned char*& p,const CDegradableInfo& v) {
    pack(p,&v.HealthPercentage,4);
    pack(p,&v.EngineGraphic,sizeof(v.EngineGraphic));
    pack(p,&v.SmashParticleEmitter,4);
    unsigned char flag=v.BlocksNavigation?1:0;
    pack(p,&flag,1);
    const unsigned long end=0x01ab6ce3;
    pack(p,&end,4);
}
CBaseClassNonCopyable::~CBaseClassNonCopyable() {}
CBaseClassNonCopyable::CBaseClassNonCopyable() {}
CDataStream::~CDataStream() {}
CDataInputStream::CDataInputStream()
    : StreamPos(0), StreamSize(available), CurrentSourcePtr(buffer), SourceChunkStreamPos(0), SourceChunkBytesRemaining(available) {}
void CDataInputStream::Close() {}
void CDataInputStream::SetPosition(unsigned long) { abort(); }
void CDataInputStream::ReadWithSrcChunkOverflow(unsigned char* target,long bytes) {
    abort();
}
void CMemoryDataInputStream::ReadCompressed(void*,long) { abort(); }
CCharString CMemoryDataInputStream::ReadNullTerminatedString() { abort(); }
CWideString CMemoryDataInputStream::ReadNullTerminatedWString() { abort(); }
CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}
void CDataInputStream::ReadCompressed(void*,long) { abort(); }
void CDataInputStream::ReadZlibCompressed(void*,long) { abort(); }
CCharString CDataInputStream::ReadNullTerminatedString() { abort(); }
CWideString CDataInputStream::ReadNullTerminatedWString() { abort(); }
void CDataInputStream::InternalReadNextSourceChunk(const unsigned char*&,long&) { abort(); }
bool CDataInputStream::NeedsBufferedRead(long) { abort(); }
void CDataInputStream::InternalReadUnbuffered(unsigned char*,long) { abort(); }

template<class T> void FABLE_FASTCALL GFSerialiseVectorBinaryIn(CMemoryDataInputStream&,std::vector<T>&);
template void std::vector<CDegradableInfo>::_M_fill_insert(CDegradableInfo*,unsigned int,const CDegradableInfo&);
template void std::vector<CDegradableInfo>::resize(unsigned int,const CDegradableInfo&);
int main(){
    for(unsigned n=0;n<=24;++n){
        unsigned char* cursor=buffer;pack(cursor,&n,4);
        CDegradableInfo original[24];
        for(unsigned i=0;i<n;++i){set(original[i],n+i);append(cursor,original[i]);}
        available=unsigned(cursor-buffer);
        CMemoryDataInputStream stream;
        std::vector<CDegradableInfo> result;
        GFSerialiseVectorBinaryIn(stream,result);
        if(result.size()!=n || stream.GetPosition()!=available)return 1;
        for(unsigned i=0;i<n;++i)if(!same(result[i],original[i]))return 2;
    }
    puts("0067f430_TEST PASS");return 0;
}
