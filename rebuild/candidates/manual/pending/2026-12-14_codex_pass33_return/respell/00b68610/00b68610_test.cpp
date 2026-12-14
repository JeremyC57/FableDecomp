#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void check(bool ok) { if(!ok) abort(); }
enum LS_LOADING_STATUS { READY=1, LOADING=2, FAILED=3 };
static int count, lod, tess, fg, textures, begins;
static int background[5], foreground[5];
static bool scene, textureResult;
static double now;
class CLandscapeGPUUpdateQueue { public: unsigned char pad[16]; };
class CEngineLandscapeMap {
public:
    LS_LOADING_STATUS UpdateBackgroundLOD(CLandscapeGPUUpdateQueue&,double,bool);
    LS_LOADING_STATUS UpdateForeground();
    void UpdateBackgroundTesselation();
};
class CEngineMap { public: CEngineLandscapeMap* landscape; };
struct Node { Node* next; Node* prev; CEngineMap* map; };
class CEngineWorldMap { public: unsigned char pad[44]; Node* head; };
class CEngineLandscapeMemoryManager {
public:
    void FreeDisposalList();
    void FrameStart();
};
class CEngineComponentLoadNewSceneParams { public: unsigned char pad[0x88]; unsigned Flags; };
class CEngineComponentParams { public: unsigned char pad[0x7c]; bool UpdateLandscape; };
class CEngineLandscapeRenderer {
public:
    unsigned char pad[4]; bool enabled; unsigned char padding[3];
    CLandscapeGPUUpdateQueue queue;
    unsigned char spare[0x63c-28];
    bool enableLOD; unsigned char p1[3];
    float timeOffset; unsigned char p2[12];
    bool enableTess; unsigned char p3[0x6b0-0x651];
    CEngineLandscapeMemoryManager* manager;
    virtual void FrameStart(const CEngineComponentParams&);
private:
    bool LoadForegroundTextures(bool);
    friend struct Exercise;
};
static CEngineLandscapeRenderer renderer;
static CEngineLandscapeMemoryManager memory;
static CEngineWorldMap world;
static Node nodes[6];
static CEngineMap maps[5];
static CEngineLandscapeMap terrain[5];
namespace NEngineInternal {
    CEngineWorldMap* GPEngineWorldMap=&world;
    CEngineLandscapeRenderer* GPLandscapeRenderer=&renderer;
}
static void reset(int n)
{
    count=n;
    lod=tess=fg=textures=begins=0;
    world.head=nodes;
    for(int i=0;i<=n;++i) {
        nodes[i].prev=nodes+(i?i-1:n);
        nodes[i].next=nodes+(i<n?i+1:0);
        if(i) { maps[i-1].landscape=terrain+i-1; nodes[i].map=maps+i-1; }
    }
    renderer.manager=&memory;
}
inline LS_LOADING_STATUS CEngineLandscapeMap::UpdateBackgroundLOD(CLandscapeGPUUpdateQueue& q,double t,bool force)
{
    check(begins==1 && !fg && !tess && !textures && lod<count && this==terrain+lod);
    check(&q==&renderer.queue && force==scene && t==(scene?(double)1.0e30f:now+renderer.timeOffset));
    return (LS_LOADING_STATUS)background[lod++];
}
inline LS_LOADING_STATUS CEngineLandscapeMap::UpdateForeground()
{
    check(begins==1 && !textures && fg<count && this==terrain+fg);
    check(scene?!tess:(!renderer.enableTess || tess==count));
    return (LS_LOADING_STATUS)foreground[fg++];
}
inline void CEngineLandscapeMap::UpdateBackgroundTesselation()
{
    check(begins==1 && !textures && (scene?fg==count:!fg) && tess<count && this==terrain+tess);
    ++tess;
}
inline bool CEngineLandscapeRenderer::LoadForegroundTextures(bool loading)
{
    check(this==&renderer && fg==count && loading==scene && !textures);
    ++textures;
    return textureResult;
}

class CEngineShadowRenderer { public: unsigned char pad[0x334]; unsigned technique; };
static CEngineShadowRenderer shadows;
namespace NEngineInternal { CEngineShadowRenderer* GPShadowRenderer=&shadows; }
class CRenderStateManager {
public:
    unsigned char pad[8];
    struct Record { void* p; unsigned spare; } stack[1280];
    unsigned depth, pad2[2], mask;
    unsigned char state[0x3a24-0x2818];
    unsigned char end[20];
    void RestoreCaptureBlock();
};
static CRenderStateManager states;
class CRenderStateCaptureBlock { static CRenderStateManager* StateManager; };
CRenderStateManager* CRenderStateCaptureBlock::StateManager=&states;
#ifndef FABLE_TEST_WITH_RESTORE
inline void CRenderStateManager::RestoreCaptureBlock()
{
    check(this==&states && textures==1 && depth>0 && depth<=2 && mask==(1u<<depth));
    check(stack[depth-1].p==&end);
    --depth; mask>>=1;
}
#endif
inline void CEngineLandscapeMemoryManager::FrameStart() { check(this==&memory && !begins && states.depth==0); ++begins; }
inline double __fastcall GFGetFastSubFrameTimer() { check(begins==1 && states.depth==2); return now; }
struct Exercise {
    static void requireTexture() { renderer.LoadForegroundTextures(scene); }
    static void run()
    {
        scene=false;
        for(int i=0;i<8192;++i) {
            reset((i>>5)%6);
            memset((char*)&renderer+sizeof(void*),0,sizeof renderer-sizeof(void*));
            renderer.manager=&memory;
            renderer.enabled=(i&1)!=0;
            renderer.enableLOD=(i&2)!=0;
            renderer.enableTess=(i&4)!=0;
            CEngineComponentParams p;
            p.UpdateLandscape=(i&8)!=0;
            shadows.technique=(i&16)?2:1;
            now=i*0.125;
            renderer.timeOffset=-i*0.0625f;
            states.depth=0; states.mask=1;
            for(int j=0;j<count;++j) foreground[j]=background[j]=1+(j+i)%3;
            renderer.CEngineLandscapeRenderer::FrameStart(p);
            bool active=renderer.enabled && p.UpdateLandscape;
            check(states.depth==0 && states.mask==1 && begins==(int)active && textures==(int)active);
            check(fg==(active?count:0) && lod==(renderer.enableLOD?fg:0) && tess==(renderer.enableTess?fg:0));
            for(int j=0;j<5;++j) {
                unsigned char* base=(unsigned char*)&renderer;
                unsigned where=j<3?0x544+j*4:0x5a0+(j-3)*4;
                unsigned baseOffset=j<3?(shadows.technique==2?0x520:0x4f4)+12*j:
                    (shadows.technique==2?0x588:0x578)+8*(j-3);
                void* selected=0;
                memcpy(&selected,base+where,sizeof selected);
                check(selected==(renderer.enabled?base+baseOffset:0));
            }
        }
    }
};
int main()
{
    // Check the fixture's event counters before exercising the linked production object.
    states.end[17]=4;
    reset(1);
    background[0]=foreground[0]=READY;
    memory.FrameStart();
    states.depth=2; states.mask=4;
    states.stack[0].p=states.stack[1].p=&states.end;
    terrain[0].UpdateBackgroundLOD(renderer.queue,GFGetFastSubFrameTimer(),false);
    terrain[0].UpdateBackgroundTesselation();
    terrain[0].UpdateForeground();
    Exercise::requireTexture();
    states.RestoreCaptureBlock(); states.RestoreCaptureBlock();
    check(!states.depth && lod==1 && tess==1 && fg==1 && textures==1);
    memset(states.stack,0,sizeof states.stack);
    Exercise::run();
    puts("00b68610_TEST PASS 8192 cases");
    return 0;
}
