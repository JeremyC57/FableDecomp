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

#include <new>
void* __cdecl operator new[](size_t) throw(std::bad_alloc);
void __cdecl operator delete[](void*) throw();
static int trees,deleted,swept,released;
static long request;
class CLandscapeBackgroundTreeNode { public: virtual ~CLandscapeBackgroundTreeNode() {++trees;} };
class CEngineLandscapePatch { public: virtual ~CEngineLandscapePatch() {++deleted;} };
class CEngineStaticMapFileBlockManager {
public:
    void ReleaseRequest(long id) { check(id==request); ++released; }
    void DeleteUnusedBlocks() { ++swept; }
};
class CEngineLandscapeMap {
public:
    void* dispatch;
    CLandscapeBackgroundTreeNode* tree;
    CEngineLandscapePatch* patches;
    unsigned char pad[20];
    CEngineStaticMapFileBlockManager* manager;
    long header[5];
    Read read;
    unsigned char palette[28];
    bool locked,dynamic,baseLoading;
    void OnMapVisibilityChanged(bool);
};
int main()
{
    CEngineStaticMapFileBlockManager manager;
    manager.ReleaseRequest(0);
    manager.DeleteUnusedBlocks();
    Read seed; current=&seed; drop=true;
    CBankFileAsyncData::DiscardAsyncData(seed);
    for(int i=0;i<8192;++i) {
        CEngineLandscapeMap m;
        bool visible=(i&1)!=0, busy=(i&2)!=0;
        m.dynamic=(i&4)!=0;
        m.manager=(i&8)?&manager:0;
        bool pending=m.baseLoading=m.manager && (i&16)!=0;
        current=&m.read;
        m.read.Data=busy?&data:0;
        request=m.header[3]=i*21;
        m.tree=(i&32)?new CLandscapeBackgroundTreeNode:0;
        int n=(i>>6)%7;
        m.patches=n?new CEngineLandscapePatch[n]:0;
        trees=deleted=swept=released=discards=0;
        m.OnMapVisibilityChanged(visible);
        bool clear=!visible && !m.dynamic;
        check(discards==(!visible&&busy?1:0) && m.read.Data==(visible&&busy?&data:0));
        check(swept==(!visible&&m.manager?1:0) && released==(clear&&pending?1:0));
        check(m.baseLoading==(!clear&&pending));
        check(trees==(clear&&(i&32)?1:0) && deleted==(clear?n:0));
        check((m.patches!=0)==(!clear&&n!=0) && (m.tree!=0)==(!clear&&(i&32)!=0));
        delete[] m.patches;
        delete m.tree;
    }
    puts("00bdc3c0_TEST PASS 8192 cases");
    return 0;
}
