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
class WriteProbe : public CDataOutputStream {
public:
    void Write(const void* data,long n) { if(n<0||countBytes+n>sizeof(buffer))abort();memcpy(buffer+countBytes,data,n);countBytes+=n; }
    void SetPosition(unsigned long) { abort(); }
    unsigned long GetPosition() const { abort(); }
    void Close() { abort(); }
};
void CDataOutputStream::WriteSLONG(long n){Write(&n,sizeof(n));}
void CDataOutputStream::WriteFloat(float f){Write(&f,sizeof(f));}
void CDataOutputStream::WriteEBOOL(bool b){unsigned char c=b?1:0;Write(&c,1);}

CCharString::CCharString() : PStringData(0) {}
CCharString::~CCharString() {if(PStringData)abort();}
CDataStream::~CDataStream() {}
CDataOutputStream::~CDataOutputStream() {}
CBaseClassNonCopyable::CBaseClassNonCopyable() {}
CBaseClassNonCopyable::~CBaseClassNonCopyable() {}
CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}
template<class T> void FABLE_FASTCALL GFSerialiseVectorBinaryOut(CDataOutputStream&,std::vector<T>&);
int main(){
    for(unsigned n=0;n<=24;++n){
        std::vector<CDegradableInfo> stages;
        unsigned char expected[2048];unsigned char* cursor=expected;
        pack(cursor,&n,4);
        for(unsigned i=0;i<n;++i){
            CDegradableInfo stage;set(stage,n+i);stages.push_back(stage);append(cursor,stages[i]);
        }
        countBytes=0;WriteProbe stream;
        GFSerialiseVectorBinaryOut(stream,stages);
        if(countBytes!=unsigned(cursor-expected)||memcmp(buffer,expected,countBytes))return 1;
    }
    puts("0067e720_TEST PASS");return 0;
}
