#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
#include "engine/CCountedPointer.h"
#include "engine/EThreadedFilePriority.h"
void* __cdecl operator new[](size_t) throw(std::bad_alloc);
void __cdecl operator delete[](void*) throw();
enum LS_LOADING_STATUS { READY=1, PENDING=2, FAILED=3 };
class CEngineCamera { public: unsigned char pad[0x54]; float pos[3]; };
class CEngineLandscapeRenderer { public: unsigned char pad[0x618]; float fadeEnd; };
static CEngineCamera camera;
static CEngineLandscapeRenderer renderer;
namespace NEngineInternal { CEngineCamera* GPCamera=&camera; CEngineLandscapeRenderer* GPLandscapeRenderer=&renderer; }
bool GEnableSIMD;
long StaticMapLoadingPriority=3;
static int errors, reads, discarded, releases, constructed, destroyed, loaded, updated, streamOpens, streamCloses;
static int wantPatchStatus[8];
static unsigned long wantSize;
static bool finished;
static unsigned char bytes[0x100];
static void check(bool b) { if(!b) ++errors; }
class CBankFileAsyncData;
#ifdef FABLE_TEST_WITH_LANDSCAPE
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void*);
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void*);
class CBankFileAsync {
public:
    unsigned char prefix[0x14c];
    unsigned long lock[6];
    void ProcessDisposalList() { ++discarded; }
};
static CBankFileAsync fileBank;
#endif
class CBankFileAsyncData {
public:
    unsigned long prefix[4], length;
#ifdef FABLE_TEST_WITH_LANDSCAPE
    unsigned long storage[5];
    CBankFileAsync* file;
    unsigned long pad[6];
    bool complete, locked, restart;
    bool IsFinished() const;
    bool Abort();
#else
    bool IsFinished() const { return finished; }
#endif
    void* GetData() { return bytes; }
#ifdef FABLE_TEST_WITH_LANDSCAPE
    static void __fastcall DiscardAsyncData(CCountedPointer<CBankFileAsyncData>&);
#else
    static void __fastcall DiscardAsyncData(CCountedPointer<CBankFileAsyncData>& v) { ++discarded; v.Reset(0); }
#endif
};
static CBankFileAsyncData data;
#ifdef FABLE_TEST_WITH_LANDSCAPE
static int aborted;
inline bool CBankFileAsyncData::Abort() { ++aborted; return false; }
#endif
static void __fastcall releaseData(void* p) { check(p==&data); ++releases; }
class CBankFileAsyncEntry {
public:
    CCountedPointer<CBankFileAsyncData> BeginReadDataAutoAlloc(unsigned long off,unsigned long count,EThreadedFilePriority priority);
};
static CBankFileAsyncEntry bank;
inline CCountedPointer<CBankFileAsyncData> CBankFileAsyncEntry::BeginReadDataAutoAlloc(unsigned long off,unsigned long count,EThreadedFilePriority priority) {
    check(this==&bank && off==0x1234 && count==wantSize && priority==THREADED_FILE_PRIORITY_NORMAL); ++reads;
    CCountedPointer<CBankFileAsyncData> value;
    value.Data=&data;value.Info=new CCPPointerInfo(1,releaseData,&data);return value;
}
class CMemoryDataInputStream {public: CMemoryDataInputStream(const void* s,unsigned long n) { check(s==bytes && n==sizeof bytes); ++streamOpens; } };
class CDataStream {public: virtual ~CDataStream() { ++streamCloses; } };
class CMovableResource {};
class CEngineLandscapeMap;
class CEngineLandscapePatch {
public:
    CEngineLandscapePatch();
    virtual ~CEngineLandscapePatch();
    CEngineLandscapeMap* map;
    char pad[0x30];
    unsigned short x,y;
    char tail[12];
    void Initialise(CEngineLandscapeMap*,long,long);
    void LoadHeader(CMemoryDataInputStream&);
    LS_LOADING_STATUS UpdateForeground(CCountedPointer<CBankFileAsyncEntry>);
    static void* __fastcall operator new[](size_t bytes, CMovableResource* owner) { check(owner!=0);return ::operator new[](bytes); }
    static void __fastcall operator delete(void* memory, CMovableResource* owner);
    static void __fastcall operator delete[](void* memory, CMovableResource* owner);
    static void __fastcall operator delete(void* memory) { operator delete(memory, 0); }
    static void __fastcall operator delete[](void* memory) { operator delete[](memory, 0); }
};
struct Tree { unsigned char pad[0xa8]; float lower[3],upper[3]; };
class CEngineLandscapeMap {
public:
    void* vtable;
    Tree* tree;
    CEngineLandscapePatch* patches;
    long width,height;
    void* engineMap;
    CCountedPointer<CBankFileAsyncEntry> entry;
    unsigned long pad20,pad24,pad28,fileOff,pad30,pad34;
    CCountedPointer<CBankFileAsyncData> async;
    unsigned char pad40[0x1c];
    bool locked,dynamic;
    LS_LOADING_STATUS UpdateForeground();
};
static CEngineLandscapeMap* state;
static int scalarFrees, arrayFrees;
inline void __fastcall CEngineLandscapePatch::operator delete(void* memory,CMovableResource* owner) { check(!owner); ++scalarFrees; ::operator delete(memory); }
inline void __fastcall CEngineLandscapePatch::operator delete[](void* memory,CMovableResource* owner) { check(!owner); ++arrayFrees; ::operator delete[](memory); }
inline CEngineLandscapePatch::CEngineLandscapePatch() { ++constructed; }
#ifndef FABLE_TEST_WITH_LANDSCAPE
inline void CEngineLandscapePatch::Initialise(CEngineLandscapeMap* owner, long left, long top)
{
    check(owner == state && owner->locked && left >= 0 && top >= 0);
    map = owner;
    x = (unsigned short)left;
    y = (unsigned short)top;
}
#endif
inline CEngineLandscapePatch::~CEngineLandscapePatch() { ++destroyed; }
inline void CEngineLandscapePatch::LoadHeader(CMemoryDataInputStream&) { check(state->locked && map==state && x==(loaded%state->width)*16 && y==(loaded/state->width)*16); ++loaded; }
inline LS_LOADING_STATUS CEngineLandscapePatch::UpdateForeground(CCountedPointer<CBankFileAsyncEntry> entry) { check(state->locked && entry.Data==&bank);return (LS_LOADING_STATUS)wantPatchStatus[updated++]; }
static void exerciseSpies()
{
    CEngineLandscapeMap m;
    state=&m;
    m.locked=true;
    m.width=1;
    m.entry.Data=&bank;
    CMemoryDataInputStream in(bytes,sizeof bytes);
    CDataStream stream;
    CEngineLandscapePatch patch;
    patch.Initialise(&m,0,0);
    patch.LoadHeader(in);
    wantPatchStatus[0]=READY;
    check(patch.UpdateForeground(m.entry)==READY);
    check(data.GetData()==bytes);
    void* block=CEngineLandscapePatch::operator new[](4,reinterpret_cast<CMovableResource*>(&m));
    CEngineLandscapePatch::operator delete[](block);
    arrayFrees=0;
#ifdef FABLE_TEST_WITH_LANDSCAPE
    fileBank.ProcessDisposalList();
    check(!data.Abort()); aborted=0;
    data.file=&fileBank;
    data.complete=false;
    check(!data.IsFinished());
#else
    check(!data.IsFinished());
    CCountedPointer<CBankFileAsyncData> empty;
    CBankFileAsyncData::DiscardAsyncData(empty);
#endif
}
static void __fastcall releaseBank(void* v) { check(v==&bank); }
static void drive(bool simd,int w,int h) {
    GEnableSIMD=simd; renderer.fadeEnd=10; camera.pos[0]=0; Tree tree; memset(&tree,0,sizeof tree);
    for(int i=0;i<3;i++){tree.lower[i]=-1;tree.upper[i]=1;}
    CEngineLandscapeMap m;state=&m;m.tree=&tree;m.patches=0;m.width=w;m.height=h;m.fileOff=0;m.locked=false;m.dynamic=false;
    m.entry.Data=&bank;m.entry.Info=new CCPPointerInfo(1,releaseBank,&bank);data.length=sizeof bytes;
    reads=discarded=releases=constructed=destroyed=loaded=updated=streamOpens=streamCloses=0;finished=false;wantSize=w*h*36;
#ifdef FABLE_TEST_WITH_LANDSCAPE
    data.complete=false; data.restart=true;
#endif
    for(int i=0;i<8;i++)wantPatchStatus[i]=READY;
    check(m.UpdateForeground()==READY && !m.locked && !reads);
    m.fileOff=0x1234;
    check(m.UpdateForeground()==PENDING && !m.locked && reads==1 && m.async.Info->RefCount==1);
    check(m.UpdateForeground()==PENDING && !m.locked && reads==1 && !constructed);
#ifdef FABLE_TEST_WITH_LANDSCAPE
    check(data.restart);
    data.complete=true;
#endif
    finished=true;
    check(m.UpdateForeground()==READY && !m.locked && constructed==w*h && loaded==w*h && updated==w*h);
#ifdef FABLE_TEST_WITH_LANDSCAPE
    check(!data.restart);
#endif
    check(streamOpens==1 && streamCloses==1 && releases==1 && m.entry.Info->RefCount==1);
    if(w*h){
        updated=0;wantPatchStatus[0]=PENDING;check(m.UpdateForeground()==PENDING && updated==w*h);
        updated=0;wantPatchStatus[0]=FAILED;check(m.UpdateForeground()==FAILED && updated==1);
    }
    camera.pos[0]=20;m.dynamic=true;updated=0;
    check(m.UpdateForeground()==READY && !m.locked && !destroyed && m.patches && updated==w*h);
    m.dynamic=false;check(m.UpdateForeground()==READY && !m.patches && destroyed==w*h);
    m.async=m.entry->BeginReadDataAutoAlloc(m.fileOff,wantSize,THREADED_FILE_PRIORITY_NORMAL);
    check(m.UpdateForeground()==READY && discarded==1 && releases==2 && !m.locked);
    m.tree=0;check(m.UpdateForeground()==READY && !m.locked);
}
int main() {
#ifdef FABLE_TEST_WITH_LANDSCAPE
    InitializeCriticalSection(fileBank.lock);
#endif
    exerciseSpies();
    for(int k=0;k<2;k++)for(int w=0;w<=3;w++)for(int h=1;h<=2;h++)drive(k!=0,w,h);
#ifdef FABLE_TEST_WITH_LANDSCAPE
    check(!aborted);
    DeleteCriticalSection(fileBank.lock);
#endif
    check(arrayFrees==12 && !scalarFrees);
    if(errors){printf("00bdc510_TEST FAIL %d\n",errors);return 1;}
    puts("LANDSCAPE_MAP_UPDATE_FOREGROUND_TEST PASS (16 scalar/SSE grids)"); return 0;
}
