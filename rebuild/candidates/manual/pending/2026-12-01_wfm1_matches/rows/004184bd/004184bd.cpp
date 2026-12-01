// CMainGameComponent::Init() -- initialise the game services, world, and player interface.
// Leaf: ?Init@CMainGameComponent@@UAEXXZ
// Flags: /O2 /Oy
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CPIXELFORMAT
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_INIT_PASS30
#define FABLE_RETAIL_CMAINGAMECOMPONENT_INIT_SETQUIT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_EDITOR
#define FABLE_RETAIL_CMAINGAMECOMPONENT_INITSOUND
#define FABLE_RETAIL_CMAINGAMECOMPONENT_CTOR
#define FABLE_RETAIL_CMAINGAMECOMPONENT_PPLAYERINTERFACE
#define FABLE_RETAIL_CMAINGAMECOMPONENT_SMART_POINTER_ACCESSORS
#define FABLE_RETAIL_CMAINGAMECOMPONENT_GETWORLD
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

extern CDisplayManager* GPDisplayManager;
extern unsigned long GWorldFrame;
extern unsigned long GRenderFrame;
extern bool GDeleteCheckPointSaveOnInitWorld;
extern bool GOnlyBuildStaticMaps;
extern const float DELTA_NOTIONAL_ZERO;

#ifdef _MSC_VER
#pragma optimize("y", off)
#pragma optimize("s", on)
#endif
void CMainGameComponent::Init()
{
    PMainGameComponent = this;
    NProgressDisplay::StartProgress(true, false, false, false, false, false);
    NProgressDisplay::SetToDisplayText(false);
    InitialiseText();
    NProgressDisplay::SetToDisplayText(true);
    CTBaseSingleton<CConsole>::Get().Initialise('`', KB_HASH, &PeekDebugFont());
    GWorldFrame = 0;
    GRenderFrame = 0;
    LastFrameRenderDuration = 1.0f / static_cast<float>(GPDisplayManager->GetRefreshRate()) + DELTA_NOTIONAL_ZERO;
    if (!CGameDefinitionManager::IsAllocated())
        CGameDefinitionManager::Set(new CGameDefinitionManager);

    NProgressDisplay::DisplayProgress("Init Thing Components", -1.0f, false, false);
    CTCBase::RegisterTCs();
    NProfileTimer::StartProfile("Init Definition Manager", 0);
    NProgressDisplay::DisplayProgress("Init Definition Manager", -1.0f, false, false);
    InitDefinitions(true);
    NProfileTimer::StartProfile("Init Graphics", 0);
    InitGraphics();
    InitialiseFonts();
    NProgressDisplay::DisplayProgress("Init Subtitled Message", -1.0f, false, false);
    CSubtitledMessage::Initialise();
    NProgressDisplay::DisplayProgress("Adding Console Variables", -1.0f, false, false);
    NProgressDisplay::DisplayProgress("Init Conversation Attitude", -1.0f, false, false);
    CConversationAttitude::Init();
    NProfileTimer::StartProfile("Init Player Manager", 0);
    NProgressDisplay::DisplayProgress("Init Player Manager", -1.0f, false, false);
    InitPlayerManager();
    NProgressDisplay::DisplayProgress("Init Player Interface", -1.0f, false, false);
    PPlayerInterface.reset(new CGamePlayerInterface(*this, *PPlayerManager));

    bool check_point_exists = false;
    if (GDeleteCheckPointSaveOnInitWorld)
    {
        CWorld::DeleteCheckPointSave();
        GDeleteCheckPointSaveOnInitWorld = false;
    }
    else
        check_point_exists = true;
    NProgressDisplay::DisplayProgress("Init World", -1.0f, false, false);
    InitWorld();
    GetWorld().SetAutoSaveCheckPointExists(check_point_exists);
    NProfileTimer::StartProfile("Init Display Engine", 0);
    NProgressDisplay::DisplayProgress("Init Display Engine", -1.0f, false, false);
    InitDisplayEngine();
    NProfileTimer::StartProfile("Create Players", 0);
    NProgressDisplay::DisplayProgress("Create Players", -1.0f, false, false);
    CreatePlayers();
    NProfileTimer::StartProfile("Init Sound", 0);
    NProgressDisplay::DisplayProgress("Init Sound", -1.0f, false, false);
    InitSound();
    if (!GOnlyBuildStaticMaps)
    {
        NProfileTimer::StartProfile("Load Particles", 0);
        NProgressDisplay::DisplayProgress("Loading particles", -1.0f, false, false);
        InitParticleEngine();
    }
    PostInit();
    if (!GOnlyBuildStaticMaps)
    {
        FrameRateSmoother.Init(60, 0);
        Client.Update(CurrentServerFrame, PeekWorldChecksum(), WorldSeed);
        if (CAFile::PathExists(L"default_user.ini"))
            CTBaseSingleton<CConsole>::Get().RunScript(L"default_user.ini");
        CTBaseSingleton<CConsole>::Get().RunScript(L"user.ini");
    }
    GFGetSystemManager()->SetAppReinitFunc(AppReinitFunc, this);
    TimePassedSinceLastUpdate = 0.0f;
    LastUpdateTime = static_cast<float>(GFGetTime());
    Initialised = true;
}
