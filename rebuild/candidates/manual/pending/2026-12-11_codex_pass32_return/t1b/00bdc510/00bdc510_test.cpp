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
class CEngineComponentParams { public: char bytes[0x7c]; bool run; };
class CEngineComponentLoadNewSceneParams { public: char bytes[0x88]; unsigned long flags; };
class CEngineLandscapeRenderer { public:
    virtual bool LoadNewScene(const CEngineComponentLoadNewSceneParams&);
    virtual void FrameStart(const CEngineComponentParams&);
    unsigned char pad[0x614]; float fadeEnd;
    unsigned char tail[0x94]; void* memory;
private: bool LoadForegroundTextures(bool);
};
static int clearCalls, frameCalls, captureRestores, sceneTextureCalls, frameTextureCalls;
class CEngineLandscapeMemoryManagerCallView { public: void ClearTexturePool(); };
void CEngineLandscapeMemoryManagerCallView::ClearTexturePool() { ++clearCalls; }
class CEngineLandscapeMemoryManager { public: void FrameStart(); };
void CEngineLandscapeMemoryManager::FrameStart() { ++frameCalls; }
class CEngineShadowRenderer { public: char bytes[0x338]; };
class CRenderStateManager { public: unsigned long bytes[0x3b00/4]; void RestoreCaptureBlock(); };
void CRenderStateManager::RestoreCaptureBlock() { ++captureRestores; --bytes[0x2808/4]; }
class CRenderStateCaptureBlock { private: static CRenderStateManager* StateManager; };
static CRenderStateManager capture; CRenderStateManager* CRenderStateCaptureBlock::StateManager=&capture;
double __fastcall GFGetFastSubFrameTimer() { return 0.125; }
struct ListLink { ListLink* next; ListLink* prev; void* mapRecord; };
class CEngineWorldMap { public: char pad[0x2c]; ListLink* end; };
static CEngineShadowRenderer shadow;
static CEngineWorldMap world;
namespace NEngineInternal { CEngineWorldMap* GPEngineWorldMap=&world; CEngineShadowRenderer* GPShadowRenderer=&shadow; }
bool CEngineLandscapeRenderer::LoadForegroundTextures(bool scene) { if(scene)++sceneTextureCalls;else ++frameTextureCalls;return false; }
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
class CBankFileAsyncData {
public:
    unsigned long prefix[4], length;
    bool IsFinished() const { return finished; }
    void* GetData() { return bytes; }
    static void __fastcall DiscardAsyncData(CCountedPointer<CBankFileAsyncData>& v) { ++discarded; v.Reset(0); }
};
static CBankFileAsyncData data;
static void __fastcall releaseData(void* p) { check(p==&data); ++releases; }
class CBankFileAsyncEntry {
public:
    CCountedPointer<CBankFileAsyncData> BeginReadDataAutoAlloc(unsigned long off,unsigned long count,EThreadedFilePriority priority);
};
static CBankFileAsyncEntry bank;
CCountedPointer<CBankFileAsyncData> CBankFileAsyncEntry::BeginReadDataAutoAlloc(unsigned long off,unsigned long count,EThreadedFilePriority priority) {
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
void __fastcall CEngineLandscapePatch::operator delete(void* memory,CMovableResource* owner) { check(!owner); ++scalarFrees; ::operator delete(memory); }
void __fastcall CEngineLandscapePatch::operator delete[](void* memory,CMovableResource* owner) { check(!owner); ++arrayFrees; ::operator delete[](memory); }
extern "C" void* __fastcall invokePatchDeleting(void*,void*,unsigned int);
#pragma comment(linker,"/alternatename:@invokePatchDeleting@12=??_ECEngineLandscapePatch@@UAEPAXI@Z")
CEngineLandscapePatch::CEngineLandscapePatch() { ++constructed; }
CEngineLandscapePatch::~CEngineLandscapePatch() { ++destroyed; }
void CEngineLandscapePatch::LoadHeader(CMemoryDataInputStream&) { check(map==state && x==(loaded%state->width)*16 && y==(loaded/state->width)*16); ++loaded; }
LS_LOADING_STATUS CEngineLandscapePatch::UpdateForeground(CCountedPointer<CBankFileAsyncEntry> entry) { check(state->locked && entry.Data==&bank);return (LS_LOADING_STATUS)wantPatchStatus[updated++]; }
void KeepFixtureSymbols(CBankFileAsyncData* d,CMemoryDataInputStream* s,CDataStream* ds) {
    d->IsFinished();d->GetData();CCountedPointer<CBankFileAsyncData> v;CBankFileAsyncData::DiscardAsyncData(v);new(s) CMemoryDataInputStream(bytes,sizeof bytes);ds->CDataStream::~CDataStream();
    void* p=CEngineLandscapePatch::operator new[](4,(CMovableResource*)1);CEngineLandscapePatch::operator delete[](p);
}
static void __fastcall releaseBank(void* v) { check(v==&bank); }
static void drive(bool simd,int w,int h) {
    GEnableSIMD=simd;renderer.fadeEnd=10;renderer.pad[4]=1;renderer.memory=&capture;camera.pos[0]=0;Tree tree;memset(&tree,0,sizeof tree);
    for(int i=0;i<3;i++){tree.lower[i]=-1;tree.upper[i]=1;}
    CEngineLandscapeMap m;state=&m;m.tree=&tree;m.patches=0;m.width=w;m.height=h;m.fileOff=0;m.locked=false;m.dynamic=false;
    m.entry.Data=&bank;m.entry.Info=new CCPPointerInfo(1,releaseBank,&bank);data.length=sizeof bytes;
    ListLink head,node; void* record=&m; head.next=head.prev=&node;node.next=node.prev=&head;node.mapRecord=&record;world.end=&head;
    CEngineComponentLoadNewSceneParams scene;scene.flags=2;
    CEngineComponentParams frame;frame.run=true;
    frameCalls=clearCalls=captureRestores=sceneTextureCalls=frameTextureCalls=0;
    reads=discarded=releases=constructed=destroyed=loaded=updated=streamOpens=streamCloses=0;finished=false;wantSize=w*h*36;
    for(int i=0;i<8;i++)wantPatchStatus[i]=READY;
    check(m.UpdateForeground()==READY && !m.locked && !reads);
    m.fileOff=0x1234;
    check(m.UpdateForeground()==PENDING && !m.locked && reads==1 && m.async.Info->RefCount==1);
    check(renderer.CEngineLandscapeRenderer::LoadNewScene(scene) && !m.locked && reads==1 && !constructed && clearCalls==1 && sceneTextureCalls==1);
    finished=true;
    renderer.CEngineLandscapeRenderer::FrameStart(frame);
    check(!m.locked && constructed==w*h && loaded==w*h && updated==w*h && frameCalls==1 && frameTextureCalls==1 && captureRestores==2);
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
extern "C" void unexpectedEnginePath() { puts("unexpected engine path"); abort(); }
int main() {
    CEngineComponentParams params; CEngineComponentLoadNewSceneParams scene;
    renderer.CEngineLandscapeRenderer::FrameStart(params);
    check(!renderer.CEngineLandscapeRenderer::LoadNewScene(scene));
    for(int k=0;k<2;k++)for(int w=0;w<=3;w++)for(int h=1;h<=2;h++)drive(k!=0,w,h);
    void* block=::operator new(sizeof(CEngineLandscapePatch));
    CEngineLandscapePatch* single=::new(block) CEngineLandscapePatch;
    check(invokePatchDeleting(single,0,1)==block && scalarFrees==1 && arrayFrees==12);
    if(errors){printf("00bdc510_TEST FAIL %d\n",errors);return 1;}
    puts("00bdc510_TEST PASS (16 scalar/SSE grids; two original renderer callers)");return 0;
}

#pragma comment(linker,"/alternatename:?UpdateBackgroundTesselation@CEngineLandscapeMapCallView@@QAEXXZ=_unexpectedEnginePath")
#pragma comment(linker,"/alternatename:?UpdateBackgroundLOD@CEngineLandscapeMapCallView@@QAE?AW4LS_LOADING_STATUS@@AAVCLandscapeGPUUpdateQueue@@N_N@Z=_unexpectedEnginePath")
#pragma comment(linker,"/alternatename:?UpdateBackgroundTesselation@CEngineLandscapeMap@@QAEXXZ=_unexpectedEnginePath")
#pragma comment(linker,"/alternatename:?UpdateBackgroundLOD@CEngineLandscapeMap@@QAE?AW4LS_LOADING_STATUS@@AAVCLandscapeGPUUpdateQueue@@N_N@Z=_unexpectedEnginePath")