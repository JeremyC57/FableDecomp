#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_COUNTERS_PASS26
// Leaf: ?UpdateForcedTickSpeed@CMainGameComponent@@QAEXXZ
// Flags: /O1 /Oy-
// Retail-asm-helper: GFFPUSetDoublePrecision, GFFPUSetRoundingNearest (engine/GFFPUSetDoublePrecision.h, engine/GFFPUSetRoundingNearest.h)
// Retail-asm: 0x00417798 `fnstcw word ptr [ebp-4]` + 0x004177AB `fldcw word ptr [ebp-4]` (GFFPUSetDoublePrecision), 0x004177AE `fnstcw word ptr [ebp-4]` + 0x004177B5 `fldcw word ptr [ebp-4]` (GFFPUSetRoundingNearest)
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_EVENTPACKAGES
#define FABLE_RETAIL_CMAINGAMECOMPONENT_UPDATE
#define FABLE_RETAIL_CMAINGAMECOMPONENT_FORCEDTICK
#define FABLE_RETAIL_CMAINGAMECOMPONENT_GAMETIME
#define FABLE_RETAIL_CMAINGAMECOMPONENT_EDITOR
#define FABLE_RETAIL_CNETWORKCLIENT_UPDATE
#define FABLE_RETAIL_CNETWORKCLIENT_GAMEEVENTPACKAGESET
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_UPDATEINPUT
#define FABLE_RETAIL_CDISPLAYENGINE_DORENDER
#define FABLE_RETAIL_CTHING_SETCURRENTTHINGMANAGER
#define FABLE_RETAIL_CSYSTEMMANAGER
#define FABLE_RETAIL_CSYSTEMMANAGER_APPACTIVE
#include "engine/CMainGameComponent.h"
#include "engine/CWorld.h"
#include "engine/CDisplayEngine.h"
#include "engine/CThing.h"
#include "engine/CSystemManager.h"
#include "engine/GFFPUSetDoublePrecision.h"
#include "engine/GFFPUSetRoundingNearest.h"
#include "engine/GFGetTime.h"
#include "engine/CThingSearchTools.h"
#define FABLE_RETAIL_CGAME_CORE_PASS23
#include "engine/CGame.h"
#include "engine/CMainGameComponentInit.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
static void require(bool good){if(!good)std::abort();}
static bool active;
static unsigned queries,reads;
static double now;
static CSystemManager* systemManager;
unsigned long GWorldFrame;
unsigned long CThingSearchTools::NoLookups;
CBaseClassNonCopyable::CBaseClassNonCopyable(){}
CBaseClassNonCopyable::~CBaseClassNonCopyable(){}
CInitBaseClass::CInitBaseClass(){}
CInitBaseClass::~CInitBaseClass(){}
CGameComponent::CGameComponent(CGame& game):Game(game){}
CGameComponent::~CGameComponent(){}
void CGameComponent::Init(){}
void CGameComponent::SetQuit(){}
CBaseClass::CBaseClass(){}
CBaseClass::~CBaseClass(){}
CMainGameComponent::CMainGameComponent(CGame& game,const CMainGameComponentInit&):CGameComponent(game){}
CMainGameComponent::~CMainGameComponent(){}
bool CMainGameComponent::Run(CGameComponent**){return false;}
void CMainGameComponent::ChangeTextureColourDepth(long){}
void CMainGameComponent::OnPreDeviceReset(){}
bool CMainGameComponent::OnPostDeviceReset(){return true;}
void CMainGameComponent::Update(){}
void CMainGameComponent::GetInputs(){std::abort();}
void CMainGameComponent::Render(){}
bool CMainGameComponent::IsEditorActive() const{return false;}
void CMainGameComponent::PostInit(){}
long CMainGameComponent::ConstantFPS=60;
CInterpolationInfo::CInterpolationInfo(){std::memset(this,0,sizeof(*this));}
namespace boost{template<class T> scoped_ptr<T>::~scoped_ptr(){}}
CSystemManager* FABLE_FASTCALL GFGetSystemManager(){return systemManager;}
bool CSystemManager::IsApplicationActive(){return active;}
double FABLE_FASTCALL GFGetTime(){now+=1.0;return now;}
bool CNetworkClient::GetGameEventPackageSet(CGameEventPackageSet*){++queries;return false;}
void CMainGameComponent::SignalFrameUpdate(){std::abort();}
void CMainGameComponent::UpdateFromEventPackageSet(const CGameEventPackageSet*){std::abort();}
double CMainGameComponent::GetPredictedTimeSinceLastRenderFrame() const{std::abort();return 0;}
double CMainGameComponent::GetCurrentGameTime() const{std::abort();return 0;}
void CWorld::UpdateInputRelatedInterpolation(){std::abort();}
long FABLE_FASTCALL CWorld::GetFrame(){++reads;return 0;}
void FABLE_FASTCALL CThing::SetCurrentThingManager(CThingManager&){std::abort();}
void CWorld::RenderUpdate(const CInterpolationInfo*){std::abort();}
void CDisplayEngine::Render(const CInterpolationInfo*,bool,bool){std::abort();}
void CRoughFrameCounter::NewFrame(){std::abort();}
class TickProbe:public CMainGameComponent{
public:
    TickProbe(CGame& game,const CMainGameComponentInit& init):CMainGameComponent(game,init){
        ForceUpdateTickSpeedMultipler=1.0f;
        ForceUpdateTickSpeedDesiredFramerate=60.0f;
    }
};
template<class T> union LiveStorage{double alignment;unsigned char bytes[sizeof(T)];T& value(){return *reinterpret_cast<T*>(bytes);}};
int main(){
    LiveStorage<CGame> game; LiveStorage<CMainGameComponentInit> init;LiveStorage<CSystemManager> system;
    systemManager=&system.value();
    TickProbe component(game.value(),init.value());
    for(unsigned i=0;i<64;++i){
        active=(i&1)!=0;queries=reads=0;now=0;
        const unsigned long sentinel=0x80000000u+i;GWorldFrame=sentinel;CThingSearchTools::NoLookups=19;
        component.UpdateForcedTickSpeed();
        require(GWorldFrame==(active?0:sentinel));
        require(CThingSearchTools::NoLookups==(active?0u:19u));
        require(queries==(active?1u:0u)&&reads==(active?2u:0u));
    }
    std::puts("00417747_TEST PASS");return 0;
}
