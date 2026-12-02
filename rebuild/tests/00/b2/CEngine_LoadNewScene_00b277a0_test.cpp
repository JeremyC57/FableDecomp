#define FABLE_SCENE_LINK_PRODUCTION
// Leaf: ?LoadNewScene@CEngine@@AAEXABVCEngineInterpolationInfo@@@Z
// Flags: /Gr
#define FABLE_RETAIL_ENGINE_LOADSCENE_PASS30
#define FABLE_RETAIL_CENGINE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CENGINE_TYPED_MEMBERS
#define FABLE_RETAIL_CENGINE_RENDER_PASS26
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_ENGINE_LOADSCENE_STRING_PASS30
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_CENGINECOMPONENT
#define FABLE_RETAIL_CENGINECOMPONENTPARAMS_INTERPOLATIONINFO
#define FABLE_RETAIL_CENGINEINTERPOLATIONINFO_NESTED_SET
#define FABLE_RETAIL_CENGINERESOURCEMANAGER
#define FABLE_RETAIL_CENGINERESOURCEMANAGER_GETGRAPHICBANK
#define FABLE_RETAIL_CENGINERESOURCEMANAGER_PROCESSLOADING_UNTIL
#define FABLE_RETAIL_CENGINECAMERA_POSITION
#define FABLE_RETAIL_CENGINECAMERA_LOOKFOV
#define FABLE_RETAIL_CENGINECAMERA_SETGAMEWINDOW
#define FABLE_RETAIL_CENGINEPRIMITIVEATTACHMENTMANAGER
#define FABLE_RETAIL_CENGINEPRIMITIVEOCCLUSIONMANAGER
#define FABLE_RETAIL_CSYSTEMMANAGER
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CGRAPHICDATABANK_ORIGINAL_METHODS_PASS22
#define FABLE_RETAIL_STLP_LIST
#include "engine/CEngineInterpolationInfo.h"
class CDataInputStream;
#include "engine/CEngine.h"
#include "engine/CEngineCamera.h"
#include "engine/CEngineComponentRenderParams.h"
#include "engine/EGraphicBankNo.h"
#include "engine/CEngineResourceManager.h"
#include "engine/CEnginePrimitiveOcclusionManager.h"
#include "engine/CEnginePrimitiveAttachmentManager.h"
#include "engine/CSystemManager.h"
#include "engine/CGraphicBankManager.h"
#include "engine/CGraphicDataBank.h"
#include "engine/GFGetTime.h"
#include "engine/NEngineInternal.h"

#ifndef FABLE_SCENE_LINK_PRODUCTION
void CEngine::LoadNewScene(const CEngineInterpolationInfo& interpolation)
{
    using namespace NEngineInternal;
    if (NewSceneFlag)
        GPResourceManager->ChangeScene();
    if (GPPrimitiveOcclusionManager)
        GPPrimitiveOcclusionManager->StartNewScene();
    double start_time = GFGetTime();
    if (CurrentCamera)
        PreloadCameras.push_back(*CurrentCamera);
    CEngineCamera camera(false);
    C2DBoxF game_window(0.0f, 0.0f, 1.0f, 1.0f);
    camera.SetGameWindow(&game_window);
    if (GPPrimitiveAttachmentManager)
        GPPrimitiveAttachmentManager->UpdateSceneForPreload();

    CEngineComponent* timed_out_component = 0;
    bool timed_out = false;
    bool loading = true;
    for (unsigned long c_step = 0; loading; ++c_step) {
        GPResourceManager->FrameEnd(CEngineComponentParams());
        GFGetSystemManager()->GetGraphicBankManager()->FrameEnd();
        GPResourceManager->GetGraphicBank(MAIN_GRAPHIC_BANK_NO)->SetTexturePointersValidForFrames(0);
        float progress = float((GFGetTime() - start_time) / (NewSceneTimeOut > 0.01f ? NewSceneTimeOut : 0.01f));
        if (progress < 0.0f) progress = 0.0f;
        else if (progress > 1.0f) progress = 1.0f;
        CEngineComponentParams component_params;
        component_params.FrameInterpolation = interpolation.Current.WFInterpolate;
        component_params.InterpolationInfo = interpolation;
        component_params.FrameID = CurrentRenderFrame;
        component_params.SceneFilterFlags = SceneFilterFlags;
        component_params.OffWorldTickProcessFlag = true;
        loading = false;
        ActorsLoading = false;
        timed_out_component = 0;
        for (unsigned long c_camera = 0; c_camera < PreloadCameras.size(); ++c_camera) {
            camera.SetGameCamera(&PreloadCameras[c_camera]);
            camera.Process(false);
            for (CArray<CEngineComponent*>::iterator itr = EngineComponents.begin(); itr != EngineComponents.end(); itr++) {
                CEngineComponent* component = *itr;
                if (component->PeekSceneFilterFlags() & SceneFilterFlags) {
                    GPResourceManager->ProcessLoading(false, 0.0);
                    CEngineComponentLoadNewSceneParams params(component_params, camera, progress, NewSceneLoadFlags);
                    if (component->LoadNewScene(params)) {
                        loading = true;
                        timed_out_component = component;
                    }
                }
            }
        }
        GPResourceManager->GetGraphicBank(MAIN_GRAPHIC_BANK_NO)->SetTexturePointersValidForFrames(1);
        double elapsed = GFGetTime() - start_time;
        float max_time = NewSceneTimeOut;
        if (ActorsLoading)
            max_time += ActorAdditionalLoadTimeout;
        if (elapsed > max_time) {
            timed_out = true;
            break;
        }
    }
    double elapsed = GFGetTime() - start_time;
    if (timed_out) {
        CCharString timed_out_name("");
        if (timed_out_component) {
            timed_out_name = timed_out_component->GetConsoleEnableFunctionName();
            timed_out_name.Replace("Enable", "");
        }
        timed_out = true;
    }
    if (NewSceneFlag) {
        PreloadStats.LastFullPreloadTime = GFGetTime();
        PreloadStats.LastFullPreloadTimedOut = timed_out;
    }
    PreloadStats.LastFastPreloadTime = GFGetTime();
    PreloadStats.LastFastPreloadTimedOut = timed_out;
    NewSceneFlag = false;
    NewSceneLoadFlags = 2;
    CutscenePreloadFlag = false;
    CameraAngleChanged = false;
    NewSceneTimeOut = 0.0f;
    PreloadCameras.clear();
    PreloadedCameraPos = GPCamera->PeekCameraPos();
    PreloadedLookVector = GPCamera->PeekLookVector();
    OffWorldTickProcessInfo.ProcessTicksBehindAccumilator = 0.0f;
    OffWorldTickProcessInfo.LastFrameTimeStamp = GFGetTime();
}
#endif
#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>

struct TextStorage {char* text;unsigned char padding[20];};
static int liveStrings,removedEnable;
const char CCharString::NullChar=0;
static CCharStringData* makeText(const char* data,size_t size) {
    TextStorage* t=(TextStorage*)malloc(sizeof(TextStorage));
    t->text=(char*)malloc(size+1);memcpy(t->text,data,size);t->text[size]=0;
    ++liveStrings;return (CCharStringData*)t;
}
static void releaseText(CCharStringData* p){if(p){TextStorage* t=(TextStorage*)p;free(t->text);free(t);--liveStrings;}}
CCharString::CCharString():PStringData(0){}
CCharString::CCharString(const char* p,long n):PStringData(makeText(p,n<0?strlen(p):(size_t)n)){}
CCharString::CCharString(const CCharString& p):PStringData(makeText(p.GetAsCharArray(),strlen(p.GetAsCharArray()))){}
CCharString::~CCharString(){releaseText(PStringData);}
const CCharString& CCharString::operator=(const CCharString& p){
    const char* text=p.GetAsCharArray();CCharStringData* own=makeText(text,strlen(text));
    if(!strcmp(text,"Fog"))++removedEnable;
    releaseText(PStringData);PStringData=own;return *this;
}
const CCharString& CCharString::operator+=(const CCharString& p){
    const char* a=GetAsCharArray();const char* b=p.GetAsCharArray();size_t n=strlen(a),m=strlen(b);
    char buffer[160];assert(n+m<sizeof buffer);memcpy(buffer,a,n);memcpy(buffer+n,b,m+1);
    releaseText(PStringData);PStringData=makeText(buffer,n+m);return *this;
}
namespace NEngineInternal{
 CEngineResourceManager* GPResourceManager;CEnginePrimitiveOcclusionManager* GPPrimitiveOcclusionManager;CEngineCamera* GPCamera;
 CEnginePrimitiveAttachmentManager* GPPrimitiveAttachmentManager;
}
static CGraphicBankManager* banks;static CSystemManager* systemManager;static CGraphicDataBank* bank;
static CEngine* engine;static const CEngineInterpolationInfo* originalInfo;
static int clocks,frames,bankFrames,bankStart,bankEnd,changes,occlusionCalls,attachCalls,processCalls,cameras,checkedComponents,consoleCalls;
static int activeMask,finishAfter,actors,maxCameras,expectedConsole;
static float frameLimit;
static const CCamera* expectedCamera;static const CEngineCamera* probeCamera;
static CCamera* gameCamera;static C2DBoxF expectedWindow;
static void equal(float a,float b){assert((float)fabs(a-b)<.0001f);}
double FABLE_FASTCALL GFGetTime(){return 100.0+(clocks++)*.25;}
CSystemManager* FABLE_FASTCALL GFGetSystemManager(){return systemManager;}
void CGraphicBankManager::FrameEnd(){assert(this==banks);++bankFrames;}
void CGraphicDataBank::SetTexturePointersValidForFrames(unsigned long n){assert(this==bank);if(n){assert(n==1&&bankStart==bankEnd+1);++bankEnd;}else{assert(bankStart==bankEnd);++bankStart;}}
void CEngineResourceManager::ChangeScene(){assert(this==NEngineInternal::GPResourceManager);++changes;}
void CEnginePrimitiveOcclusionManager::StartNewScene(){assert(this==NEngineInternal::GPPrimitiveOcclusionManager);++occlusionCalls;}
void CEnginePrimitiveAttachmentManager::UpdateSceneForPreload(){assert(this==NEngineInternal::GPPrimitiveAttachmentManager);++attachCalls;}
void CEngineResourceManager::ProcessLoading(bool flag,double until){assert(!flag&&until==0);++processCalls;}
CEngineInterpolationInfo::CEngineInterpolationInfo(){}
CEngineComponent::CEngineComponent(){}
CEngineComponent::~CEngineComponent(){}
void CEngineComponent::FrameStart(const CEngineComponentParams&){}
void CEngineComponent::FrameEnd(const CEngineComponentParams&){++frames;}
bool CEngineComponent::LoadNewScene(const CEngineComponentLoadNewSceneParams&){assert(false);return false;}
void CEngineComponent::Render(const CEngineComponentRenderParams&){}
void CEngineComponent::PreLayerRender(const CEngineComponentRenderParams&){}
void CEngineComponent::PostLayerRender(const CEngineComponentRenderParams&){}
void CEngineComponent::WorldFrameUpdate(bool){}
void CEngineComponent::PausedWorldFrameUpdate(){}
CCharString CEngineComponent::GetConsoleEnableFunctionName(){assert(false);return CCharString();}
void CEngineComponent::OnReleaseDefaultPoolResources(){}
bool CEngineComponent::OnRestoreDefaultPoolResources(){return true;}
struct Component:CEngineComponent {
 int id;unsigned long filter;
 virtual unsigned long PeekSceneFilterFlags()const{return filter;}
 virtual bool LoadNewScene(const CEngineComponentLoadNewSceneParams& p){
  ++checkedComponents;assert(p.Params.FrameID==1234&&p.Params.OffWorldTickProcessFlag&&p.Params.SceneFilterFlags==(unsigned long)activeMask);
  equal(p.Params.FrameInterpolation,originalInfo->Current.WFInterpolate);
  assert(!memcmp(&p.Params.InterpolationInfo,originalInfo,sizeof *originalInfo));
  assert(&p.Camera==probeCamera&&p.Flags==7&&bankStart==frames&&bankEnd==frames-1);
  float progress=(float)(((2*frames-1)*.25)/(frameLimit>.01f?frameLimit:.01f));
  equal(p.Progress,progress>1?1:progress);
  if(actors&&id==1)engine->ActorsLoading=true;
  return frames<finishAfter;
 }
 virtual CCharString GetConsoleEnableFunctionName(){assert(id==expectedConsole);++consoleCalls;return CCharString("EnableFogEnable");}
};
CEngineCamera::CEngineCamera(bool b){assert(!b);GameCamera=0;GameWindow=0;probeCamera=this;}
unsigned long CEngineCamera::PeekSceneFilterFlags()const{return 1;}
void CEngineCamera::SetGameWindow(const C2DBoxF* p){assert(!p->TLX&&!p->TLY&&p->BRX==1&&p->BRY==1);GameWindow=p;}
void CEngineCamera::SetGameCamera(const CCamera* p){assert(p);GameCamera=p;expectedCamera=p;}
void CEngineCamera::Process(bool b){
 assert(!b&&GameWindow&&GameCamera==expectedCamera&&maxCameras>0);
 int cameraIndex=cameras%maxCameras;
 assert(GameCamera==engine->PreloadCameras.begin()+cameraIndex);
 ++cameras;
}
void CEngine::Render(const CEngineInterpolationInfo& i,unsigned long){LoadNewScene(i);}
static void writePointer(void* obj,unsigned off,const void* value){memcpy((char*)obj+off,&value,4);}
int main(){
 for(int s=0;s<1024;++s){
  unsigned long rawEngine[sizeof(CEngine)/4]={0},rawResource[0x970/4]={0},rawSystem[sizeof(CSystemManager)/4]={0};
  long ext[16]={0};Component component[3],resource;
  memcpy(rawResource,&resource,4);
  using namespace NEngineInternal;
  GPResourceManager=(CEngineResourceManager*)rawResource;GPPrimitiveOcclusionManager=(s&4)?(CEnginePrimitiveOcclusionManager*)ext:0;
  NEngineInternal::GPPrimitiveAttachmentManager=(s&8)?(CEnginePrimitiveAttachmentManager*)ext:0;
  systemManager=(CSystemManager*)rawSystem;banks=(CGraphicBankManager*)(ext+1);bank=(CGraphicDataBank*)(ext+2);
  writePointer(rawResource,0x954,bank);writePointer(rawSystem,0x6c,banks);
  engine=(CEngine*)rawEngine;CEngineCamera globalCamera(false);GPCamera=&globalCamera;
  C3DVector position(7,8,9),look(2,3,4);
  memcpy((void*)&globalCamera.PeekCameraPos(),&position,sizeof position);
  memcpy((void*)&globalCamera.PeekLookVector(),&look,sizeof look);
  CEngineInterpolationInfo info;memset(&info,0,sizeof info);info.Current.WFInterpolate=.25f;info.WFServerCurrentTime=123;originalInfo=&info;
  CCamera extra;memset(&extra,0,sizeof extra);unsigned pre=(s>>5)%3;bool hasCurrent=(s&2)!=0;
  unsigned cap=pre+((s>>4)&1);CCamera* stored=cap?(CCamera*)malloc(cap*sizeof(CCamera)):0;
  if(cap)memset(stored,0,cap*sizeof(CCamera));
  writePointer(engine,0x3c,stored);writePointer(engine,0x40,stored?stored+pre:0);writePointer(engine,0x44,stored?stored+cap:0);
  engine->CurrentCamera=hasCurrent?&extra:0;maxCameras=(int)pre+hasCurrent;
  CEngineComponent* list[3];int count=(s>>3)%4,eligible=0;expectedConsole=-1;actors=(s>>7)&1;activeMask=(s>>2)%4;
  for(int i=0;i<3;++i){component[i].id=i;component[i].filter=1u<<(i%2);list[i]=&component[i];
     if(i<count&&(component[i].filter&activeMask)){++eligible;expectedConsole=i;}}
  writePointer(engine,0x168,list);writePointer(engine,0x16c,list+count);writePointer(engine,0x170,list+3);
  bool full=(s&1)!=0;engine->NewSceneFlag=full;engine->NewSceneLoadFlags=7;engine->SceneFilterFlags=activeMask;engine->CurrentRenderFrame=1234;
  float limits[]={-.25f,.25f,.5f,1.f,4.f};frameLimit=limits[(s>>4)%5];engine->NewSceneTimeOut=frameLimit;engine->ActorAdditionalLoadTimeout=1;
  finishAfter=1+(s>>7)%4;clocks=frames=bankFrames=bankStart=bankEnd=changes=occlusionCalls=attachCalls=processCalls=cameras=checkedComponents=consoleCalls=removedEnable=0;
  engine->CEngine::Render(info,0);
  bool didActors=actors&&maxCameras&&count>=2&&(activeMask&2);
  int frameCount=0;bool wantsMore,timeout;
  do{++frameCount;wantsMore=maxCameras&&eligible&&frameCount<finishAfter;timeout=.5*frameCount>frameLimit+(didActors?1.f:0.f);}while(wantsMore&&!timeout);
  assert(frames==frameCount&&bankFrames==frames&&bankStart==frames&&bankEnd==frames);
  assert(cameras==maxCameras*frames&&processCalls==cameras*eligible&&checkedComponents==processCalls);
  assert(bool(changes)==full&&occlusionCalls==bool(GPPrimitiveOcclusionManager)&&attachCalls==bool(NEngineInternal::GPPrimitiveAttachmentManager));
  assert(consoleCalls==(timeout&&wantsMore)&&removedEnable==consoleCalls&&liveStrings==0);
  assert(engine->PreloadStats.LastFastPreloadTimedOut==timeout);
  if(full){assert(engine->PreloadStats.LastFullPreloadTimedOut==timeout);assert(engine->PreloadStats.LastFullPreloadTime==100+.25*(2*frames+2));}
  assert(engine->PreloadStats.LastFastPreloadTime==100+.25*(2*frames+2+full));
  assert(engine->OffWorldTickProcessInfo.LastFrameTimeStamp==100+.25*(2*frames+3+full));
  assert(!engine->NewSceneFlag&&engine->NewSceneLoadFlags==2&&!engine->CameraAngleChanged&&engine->NewSceneTimeOut==0&&engine->PreloadCameras.empty());
  assert(!memcmp(&engine->PreloadedCameraPos,&position,sizeof position)&&!memcmp(&engine->PreloadedLookVector,&look,sizeof look));
  free(engine->PreloadCameras.begin());
 }
 puts("00b277a0_TEST PASS");return 0;
}