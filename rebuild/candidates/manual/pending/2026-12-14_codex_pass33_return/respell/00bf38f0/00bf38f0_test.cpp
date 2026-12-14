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

static int deleted,visited,freed,water;
class CLandscapeLayerMesh {
public:
    virtual ~CLandscapeLayerMesh() { ++deleted; }
    char pad[56];
    CLandscapeLayerMesh* next;
    void DeleteForegroundVertexBuffer() { ++visited; }
};
class CWaterPatchMesh { public: virtual ~CWaterPatchMesh() { ++water; } };
static unsigned short storage[8];
class CEngineLandscapeMemoryManager {
public:
    void FreeVirtual(void* block) { check(block==storage); ++freed; }
};
class CEngineLandscapeRenderer {
public:
    unsigned char pad[0x6b0]; CEngineLandscapeMemoryManager* manager;
};
namespace NEngineInternal { CEngineLandscapeRenderer* GPLandscapeRenderer; }
class CEngineLandscapePatch {
public:
    char pad[8];
    CLandscapeLayerMesh* head;
    unsigned short* ids;
    long spare;
    CWaterPatchMesh* surface;
    char space[36];
    unsigned char flags;
    Read read;
    void Clear();
};
int main()
{
    CEngineLandscapeMemoryManager manager;
    CEngineLandscapeRenderer renderer;
    renderer.manager=&manager;
    NEngineInternal::GPLandscapeRenderer=&renderer;
    Read seed;
    current=&seed; drop=true;
    CBankFileAsyncData::DiscardAsyncData(seed);
    CLandscapeLayerMesh tail;
    tail.DeleteForegroundVertexBuffer();
    manager.FreeVirtual(storage);
    for(int i=0;i<8192;++i) {
        CEngineLandscapePatch p;
        p.flags=(unsigned char)i;
        current=&p.read;
        bool mesh=(i&256)!=0;
        p.head=mesh?new CLandscapeLayerMesh:0;
        tail.next=0;
        if(mesh) p.head->next=(i&512)?&tail:0;
        p.ids=(i&1024)?storage:0;
        p.surface=(i&2048)?new CWaterPatchMesh:0;
        p.read.Data=(i&4096)?&data:0;
        deleted=visited=freed=water=discards=0;
        p.Clear();
        check(!p.head && !p.ids && !p.surface && !p.read.Data);
        check(discards==1 && deleted==(mesh?1:0) && freed==((i&1024)?1:0) && water==((i&2048)?1:0));
        check(visited==(mesh&&(i&2)?((i&512)?2:1):0));
        check(p.flags==(i&((mesh || (i&2))?248:255)));
    }
    puts("00bf38f0_TEST PASS 8192 cases");
    return 0;
}
