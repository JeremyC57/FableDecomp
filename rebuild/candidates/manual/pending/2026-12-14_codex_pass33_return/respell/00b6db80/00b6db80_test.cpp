#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include "engine/CCountedPointer.h"
class CBankFileAsyncData;
typedef CCountedPointer<CBankFileAsyncData> Read;
static void check(bool ok) { if(!ok) abort(); }
static Read* current;
static bool drop;
static int discards;
class CBankFileAsyncData {
public:
    static void __fastcall DiscardAsyncData(Read& read)
    {
        check(&read==current);
        ++discards;
        if(drop) read.ReleaseData();
    }
};
static CBankFileAsyncData data;

class CIndexBuffer { public: char pad[20]; void Uninitialise(); };
class CVertexBufferWin32 { public: char pad[52]; void Uninitialise(); };
class CBankFileAsyncEntry {};
class CEngineWaterRenderer {
public:
    char pad[104];
    CIndexBuffer indices;
    CVertexBufferWin32 vertices;
    long vertexCount,polyCount;
    char pad2[0x276-0xb8];
    bool background;
    char pad3[0x5a8-0x277];
    void* file;
    void* prefix;
    CCountedPointer<CBankFileAsyncEntry> entry;
    Read read;
    void CloseStaticMap();
};
static CEngineWaterRenderer* active;
static int step,released;
inline void CVertexBufferWin32::Uninitialise()
{
    check(this==&active->vertices && !step && active->background); ++step;
}
inline void CIndexBuffer::Uninitialise()
{
    check(this==&active->indices && step==1 && !active->vertexCount && active->background); ++step;
}
static void __fastcall release(void*) { ++released; }
int main()
{
    CBankFileAsyncEntry entry;
    CEngineWaterRenderer seed;
    active=&seed; seed.background=true; seed.vertexCount=0; current=&seed.read;
    seed.vertices.Uninitialise(); seed.indices.Uninitialise();
    CBankFileAsyncData::DiscardAsyncData(seed.read);
    for(int i=0;i<8192;++i) {
        CEngineWaterRenderer r;
        active=&r; current=&r.read;
        bool bg=(i&1)!=0, load=(i&2)!=0;
        drop=(i&4)!=0;
        r.file=&entry; r.background=bg; r.vertexCount=i+5; r.polyCount=i+7;
        r.entry.Data=&entry; r.entry.Info=new CCPPointerInfo(1,release,&entry);
        if(load) {
            r.read.Data=&data;
            r.read.Info=new CCPPointerInfo(1,release,&data);
        }
        step=discards=released=0;
        r.CloseStaticMap();
        check(step==(bg?2:0) && !r.background && !r.file);
        check(r.vertexCount==(bg?0:i+5) && r.polyCount==(bg?0:i+7));
        check(discards==(load?1:0) && released==(load?2:0));
        check(!r.read.Data && !r.read.Info && r.entry.Data==(load?0:&entry));
    }
    puts("00b6db80_TEST PASS 8192 cases");
    return 0;
}
