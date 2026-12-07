// The separate production object supplies CMainGameComponent::Init. The fixture
// uses the shared game-component layout and substitutes its process-wide services.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cwchar>
#define FABLE_RETAIL_PASS22_CREATURE_GENERATOR_DEBUG
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CPIXELFORMAT
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CGAME_CORE_PASS23
#define FABLE_RETAIL_CDISKFILEWIN32_DEFAULTCTOR
#define FABLE_RETAIL_CMAINGAMECOMPONENT_INIT_PASS30
#define FABLE_RETAIL_CMAINGAMECOMPONENT_INIT_SETQUIT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_EDITOR
#define FABLE_RETAIL_CMAINGAMECOMPONENT_INITSOUND
#define FABLE_RETAIL_CMAINGAMECOMPONENT_PPLAYERINTERFACE
#define FABLE_RETAIL_CMAINGAMECOMPONENT_EVENTPACKAGES
#define FABLE_RETAIL_CNETWORKCLIENT_UPDATE
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CDISKFILEWIN32
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_QUEST_COMPLETION_SAVE_PASS26
#define FABLE_RETAIL_CDISPLAYMANAGER
#define FABLE_RETAIL_CDISPLAYMANAGER_VIDEODEFAULTS
#define FABLE_RETAIL_CPIXELFORMAT_COLOURDEPTH
#define FABLE_RETAIL_CSYSTEMMANAGER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_EXPRESSION_FRAME
#define FABLE_RETAIL_CTBASESINGLETON_GET_DECL
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBASE_REGISTRY
#define FABLE_RETAIL_CSUBTITLEDMESSAGE_PASS29
#define FABLE_RETAIL_SUBTITLE_GETMESSAGES_PASS30
#define FABLE_RETAIL_NPROGRESSDISPLAY_STARTPROGRESS
#include "engine/CMainGameComponent.h"
class CEnginePrimitivePrepareInfo;
#include "engine/CGamePlayerInterface.h"
#include "engine/CConsole.h"
#include "engine/CWorld.h"
#include "engine/Win32Types.h"
#include "engine/Direct3D9Types.h"
#include "engine/CDisplayManager.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CSystemManager.h"
#include "engine/CConversationAttitude.h"
#include "engine/CSubtitledMessage.h"
#include "engine/CTCBase.h"
#include "engine/GFGetTime.h"
#include "engine/NProgressDisplay.h"
#include "fable_profile.h"


#include "engine/CGame.h"
#include "engine/CMainGameComponentInit.h"
#include "engine/CPlayerManager.h"
#include "engine/CFontBank.h"
#include "engine/CFrameRateSmoother.h"
#include <new>
#define CHECK(x) do { if (!(x)) {std::printf("assertion %d\n",__LINE__);std::exit(1);} } while (0)
static char calls[160];
static unsigned used;
static void note(char event) { CHECK(used+1<sizeof(calls));calls[used++]=event;calls[used]=0; }
static bool allocated,hasDefault;
static unsigned resets,constructions,particles,scripts,network,reinitialised;
// Service contracts that take references only use the fixture's aligned storage
// as an identity. CMainGameComponent, its network client, and both newly allocated
// services execute their real class constructors defined below.
template<class T> union ServiceStorage {
    double align;
    char bytes[sizeof(T)];
    T& ref(){return *reinterpret_cast<T*>(bytes);}
};
static ServiceStorage<CPlayerManager> playerStorage;
static ServiceStorage<CFontBank> fontStorage;
static ServiceStorage<CDisplayManager> displayStorage;
static ServiceStorage<CSystemManager> systemStorage;
static CPlayerManager& player=playerStorage.ref();
static CFontBank& font=fontStorage.ref();
static CDisplayManager& display=displayStorage.ref();
static CSystemManager& systemManager=systemStorage.ref();
static CGameDefinitionManager* definitions;
static CGamePlayerInterface* currentInterface;
CDisplayManager* GPDisplayManager=&display;
unsigned long GWorldFrame,GRenderFrame;
bool GDeleteCheckPointSaveOnInitWorld,GOnlyBuildStaticMaps;
extern const float DELTA_NOTIONAL_ZERO=0.00001f;
static const char* liveText;
static const wchar_t* liveWideText;
CCharString::CCharString(const char* s,long length){CHECK(length==-1);liveText=s;}
CCharString::~CCharString(){}
CWideString::CWideString(const wchar_t* s){liveWideText=s;}
CWideString::~CWideString(){}
template<> CConsole& FABLE_FASTCALL CTBaseSingleton<CConsole>::Get(){static ServiceStorage<CConsole> value;return value.ref();}
void CConsole::Initialise(char open,EInputKey close,const CFontBank* f)
{CHECK(open=='`' && close==KB_HASH && f==&font);note('C');}
void CConsole::RunScript(const CWideString& name)
{
    if(!std::wcscmp(liveWideText,L"default_user.ini")) {CHECK(hasDefault);note('d');}
    else {CHECK(!std::wcscmp(liveWideText,L"user.ini"));note('u');}
    ++scripts;
}
bool FABLE_FASTCALL CAFile::PathExists(const CWideString& name)
{CHECK(!std::wcscmp(liveWideText,L"default_user.ini"));note('f');return hasDefault;}
namespace NProgressDisplay {
void FABLE_FASTCALL StartProgress(bool a,bool b,bool c,bool d,bool e,bool f)
{CHECK(a&&!b&&!c&&!d&&!e&&!f);note('S');}
void FABLE_FASTCALL SetToDisplayText(bool b){note(b?'T':'t');}
void FABLE_FASTCALL DisplayProgress(const CCharString& s,float p,bool b,bool c)
{CHECK(liveText[0]&&p==-1.0f&&!b&&!c);}
}
namespace NProfileTimer {
void FABLE_FASTCALL StartProfile(const CCharString& s,long level){CHECK(liveText[0]&&level==0);}
}
void FABLE_FASTCALL CTCBase::RegisterTCs(){note('R');}
void FABLE_FASTCALL CSubtitledMessage::Initialise(){note('H');}
void FABLE_FASTCALL CConversationAttitude::Init(){note('A');}
bool CFrameRateSmoother::Init(long samples,long frames){CHECK(samples==60&&!frames);note('F');return true;}
void CGameDefinitionManager::InitAndCompile(){}
CGameDefinitionManager::~CGameDefinitionManager(){}
CDefinitionManager::~CDefinitionManager(){}
CGameDefinitionManager::CGameDefinitionManager(){++constructions;note('N');}
bool FABLE_FASTCALL CGameDefinitionManager::IsAllocated(){note('Q');return allocated;}
void FABLE_FASTCALL CGameDefinitionManager::Set(CGameDefinitionManager* p){CHECK(p);definitions=p;note('D');}
void FABLE_FASTCALL CWorld::DeleteCheckPointSave(){note('X');}
CGamePlayerInterface::CGamePlayerInterface(const CMainGameComponent& game,const CPlayerManager& m) : Component(game),PlayerManager(m)
{CHECK(&m==&player);note('I');}
CGamePlayerInterface::~CGamePlayerInterface(){}
bool CGamePlayerInterface::GetGameEvent(CGameEvent&) const{return false;}
CInputProcessManager::CInputProcessManager(){}
CInputProcessManager::~CInputProcessManager(){}
namespace boost {
template<class T> scoped_ptr<T>::~scoped_ptr(){}
template<> void scoped_ptr<CGamePlayerInterface>::reset(CGamePlayerInterface* p)
{CHECK(p);currentInterface=p;ptr=p;++resets;note('P');}
template<> void scoped_ptr<CWorld>::reset(CWorld* p){ptr=p;}
}
CBaseClass::CBaseClass(){}
CBaseClass::~CBaseClass(){}
CInitBaseClass::CInitBaseClass(){}
CInitBaseClass::~CInitBaseClass(){}
CBaseClassNonCopyable::CBaseClassNonCopyable(){}
CBaseClassNonCopyable::~CBaseClassNonCopyable(){}
CGameComponent::CGameComponent(CGame& game):Game(game){}
CGameComponent::~CGameComponent(){}
void CGameComponent::Init(){}
void CGameComponent::SetQuit(){}
CMainGameComponent* CMainGameComponent::PMainGameComponent=0;
CMainGameComponent::CMainGameComponent(CGame& game,const CMainGameComponentInit&):CGameComponent(game){}
CMainGameComponent::~CMainGameComponent(){}
void CMainGameComponent::SetQuit(){}
bool CMainGameComponent::Run(CGameComponent**){return false;}
void CMainGameComponent::ChangeTextureColourDepth(long){}
void CMainGameComponent::OnPreDeviceReset(){}
bool CMainGameComponent::OnPostDeviceReset(){return true;}
void CMainGameComponent::Update(){}
void CMainGameComponent::GetInputs(){}
void CMainGameComponent::Render(){}
bool CMainGameComponent::IsEditorActive() const{return false;}
void CMainGameComponent::PostInit(){note('O');}
void CMainGameComponent::InitialiseText(){note('i');}
void CMainGameComponent::InitialiseFonts(){note('h');}
bool CMainGameComponent::InitDefinitions(bool flag){CHECK(flag);note('a');return true;}
bool CMainGameComponent::InitGraphics(){note('g');return true;}
void CMainGameComponent::InitPlayerManager(){note('m');}
void CMainGameComponent::InitWorld(){note('w');}
void CMainGameComponent::InitDisplayEngine(){note('e');}
void CMainGameComponent::CreatePlayers(){note('p');}
void CMainGameComponent::InitSound(){note('s');}
void CMainGameComponent::InitParticleEngine(){++particles;note('r');}
void FABLE_FASTCALL CMainGameComponent::AppReinitFunc(void* p){CHECK(p==PMainGameComponent);++reinitialised;}
unsigned long CMainGameComponent::PeekWorldChecksum() const{return 0x4567;}
void CNetworkClient::Update(long f,unsigned long c,unsigned long seed)
{CHECK(f==951 && c==0x4567 && seed==815);++network;note('n');}
CSystemManager* FABLE_FASTCALL GFGetSystemManager(){note('Y');return &systemManager;}
double FABLE_FASTCALL GFGetTime(){note('Z');return 25.25;}
class GameProbe : public CMainGameComponent {
public:
    GameProbe(CGame& g,const CMainGameComponentInit& i,CWorld& w):CMainGameComponent(g,i) {
        CPlayerManager* m=&player;CFontBank* f=&font;
        std::memcpy(PPlayerManager,&m,sizeof(m));PDebugFont.Data=f;
        PWorld.reset(&w);WorldSeed=815;CurrentServerFrame=951;Initialised=false;
        TimePassedSinceLastUpdate=99.0f;LastUpdateTime=-1;
    }
    void check() {
        CHECK(this==PMainGameComponent&&Initialised&&PPlayerInterface.get()==currentInterface);
        CHECK(TimePassedSinceLastUpdate==0&&LastUpdateTime==25.25f);
        double expected=1.0/display.GetRefreshRate()+DELTA_NOTIONAL_ZERO;
        CHECK(LastFrameRenderDuration>expected-0.000001&&LastFrameRenderDuration<expected+0.000001);
    }
};
int main()
{
    ServiceStorage<CGame> gameStorage;ServiceStorage<CMainGameComponentInit> initStorage;
    CGame& game=gameStorage.ref();CMainGameComponentInit& init=initStorage.ref();
    for(unsigned i=0;i!=32;++i) {
        ServiceStorage<CWorld> worldStorage;CWorld& world=worldStorage.ref();GameProbe component(game,init,world);char expected[160];
        allocated=(i&1)!=0;GDeleteCheckPointSaveOnInitWorld=(i&2)!=0;
        GOnlyBuildStaticMaps=(i&4)!=0;hasDefault=(i&8)!=0;long refresh=(i&16)?60:120;std::memcpy(displayStorage.bytes+0x1c8,&refresh,sizeof(refresh));
        bool shouldDelete=GDeleteCheckPointSaveOnInitWorld;
        world.SetAutoSaveCheckPointExists(shouldDelete);GWorldFrame=12;GRenderFrame=9;
        used=0;resets=constructions=particles=scripts=network=reinitialised=0;
        currentInterface=0;definitions=0;systemManager.SetAppReinitFunc(0,0);
        component.CMainGameComponent::Init();
        std::strcpy(expected,"StiTCQ");if(!allocated)std::strcat(expected,"ND");
        std::strcat(expected,"RaghHAmIP");if(shouldDelete)std::strcat(expected,"X");
        std::strcat(expected,"weps");if(!GOnlyBuildStaticMaps)std::strcat(expected,"r");
        std::strcat(expected,"O");
        if(!GOnlyBuildStaticMaps){std::strcat(expected,"Fnf");if(hasDefault)std::strcat(expected,"d");std::strcat(expected,"u");}
        std::strcat(expected,"YZ");CHECK(!std::strcmp(calls,expected));
        CHECK(!GWorldFrame&&!GRenderFrame&&!GDeleteCheckPointSaveOnInitWorld);
        CHECK((worldStorage.bytes[0x140]!=0)==!shouldDelete&&constructions==!allocated&&resets==1);
        CHECK(particles==!GOnlyBuildStaticMaps&&network==!GOnlyBuildStaticMaps);
        CHECK(scripts==(GOnlyBuildStaticMaps?0u:(hasDefault?2u:1u)));
        void (FABLE_FASTCALL *callback)(void*)=0;void* context=0;
        std::memcpy(&callback,systemStorage.bytes+0xf0,sizeof(callback));
        std::memcpy(&context,systemStorage.bytes+0xf4,sizeof(context));
        CHECK(callback&&context==&component);callback(context);CHECK(reinitialised==1);
        component.check();::operator delete(currentInterface);if(definitions)::operator delete(definitions);
    }
    std::puts("004184bd_TEST PASS");return 0;
}

// Native virtual tables require the unused file and resource operations. Any
// unexpected call through those services fails the fixture immediately.
#include "engine/CFileInformation.h"
CLinkedList<CAInputProcess>::CLinkedList(){}
CWideString::CWideString(){}
CFailedAllocationHandler::~CFailedAllocationHandler(){}
CResourceList::~CResourceList(){}
bool CResourceList::HandleFailedAllocation(unsigned long){std::abort();return false;}
CProcessedInput::CProcessedInput(){}
CSavedInputEvent::CSavedInputEvent(){}
CSavedInputEvent::~CSavedInputEvent(){}
CResource::CResource(){}
CResource::~CResource(){}
bool CResource::UnloadResource(){std::abort();return false;}
unsigned long CResource::GetUnloadableMemory() const{std::abort();return 0;}
bool CResource::IsResourceLoaded() const{std::abort();return false;}
void CResource::OnResourceLoaded(){std::abort();}
bool CResource::CanAbortResourceLoad(long) const{std::abort();return false;}
void CResource::OnResourceLoadAborted(){std::abort();}
unsigned long CResource::GetDebugMemoryInUse() const{std::abort();return 0;}
void CResource::ResetDebugMemoryInUse(){std::abort();}
bool CAFile::IsIOFinished() const{std::abort();return false;}
long CAFile::GetAlignment() const{std::abort();return 0;}
CFileInformation CAFile::GetFileInformation(){std::abort();return CFileInformation();}
void CDiskFileWin32::Open(const CWideString&,FileAccessType,unsigned long){std::abort();}
void CDiskFileWin32::Close(){}
void CDiskFileWin32::Read(void*,long,CASuspendableProcess*){std::abort();}
void CDiskFileWin32::Write(const void*,long,CASuspendableProcess*){std::abort();}
void CDiskFileWin32::SetPosition(long){std::abort();}
void CDiskFileWin32::MovePosition(long){std::abort();}
void CDiskFileWin32::SetLength(long){std::abort();}
bool CDiskFileWin32::IsOpen() const{std::abort();return false;}
CWideString CDiskFileWin32::GetPathname() const{std::abort();return CWideString();}
CFileInformation CDiskFileWin32::GetFileInformation(){std::abort();return CFileInformation();}
CAFile* CDiskFileWin32::Clone() const{std::abort();return 0;}
CInputEvent::CInputEvent(){}
CInputEvent::~CInputEvent(){}
void CIVCountedPointeeBase::Delete() const{std::abort();}
// R54-2 (agent BEH55): engine/CDiskFileWin32.h now declares GetPosition out of line (retail slot 7 = 0x0099ABD0), so this test,
// which emits the CDiskFileWin32 vtable, defines it as the header-inline body it used before (the cached Position).
long CDiskFileWin32::GetPosition() const { return Position; }
