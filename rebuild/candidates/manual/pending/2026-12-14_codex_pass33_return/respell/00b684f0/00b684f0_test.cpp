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
    virtual bool LoadNewScene(const CEngineComponentLoadNewSceneParams&);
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

inline void CEngineLandscapeMemoryManager::FreeDisposalList() { check(this==&memory && !begins); ++begins; }
struct Exercise {
    static void requireTexture() { renderer.LoadForegroundTextures(scene); }
    static void run()
    {
        scene=true;
        for(int i=0;i<32768;++i) {
            reset((i/16)%6);
            renderer.enabled=(i&1)!=0;
            renderer.enableLOD=(i&2)!=0;
            textureResult=(i&4)!=0;
            CEngineComponentLoadNewSceneParams p;
            p.Flags=(i&8)?2:0;
            bool fail=false,pending=false;
            int wantLod=0,wantFg=0;
            unsigned value=(unsigned)i*2654435761u;
            for(int j=0;j<count;++j) {
                background[j]=1+value%3; value/=3;
                foreground[j]=1+value%3; value/=3;
            }
            if(renderer.enabled) {
                for(int k=0;k<2 && !fail;++k) {
                    if(!k && (p.Flags || !renderer.enableLOD)) continue;
                    for(int j=0;j<count && !fail;++j) {
                        int v=k?foreground[wantFg++]:background[wantLod++];
                        pending|=v==LOADING; fail=v==FAILED;
                    }
                }
            }
            bool result=renderer.CEngineLandscapeRenderer::LoadNewScene(p);
            bool complete=renderer.enabled && !fail;
            check(result==(complete && (textureResult||pending)));
            check(lod==wantLod && fg==wantFg && begins==(int)renderer.enabled && textures==(int)complete);
            check(tess==((complete&&!pending&&!p.Flags)?count:0));
        }
    }
};
int main()
{
    // Check the fixture's event counters before exercising the linked production object.
    reset(1);
    background[0]=foreground[0]=READY;
    scene=true;
    memory.FreeDisposalList();
    terrain[0].UpdateBackgroundLOD(renderer.queue,(double)1.e30f,true);
    terrain[0].UpdateForeground();
    terrain[0].UpdateBackgroundTesselation();
    Exercise::requireTexture();
    check(lod==1 && tess==1 && fg==1 && textures==1);
    Exercise::run();
    puts("00b684f0_TEST PASS 32768 cases");
    return 0;
}
