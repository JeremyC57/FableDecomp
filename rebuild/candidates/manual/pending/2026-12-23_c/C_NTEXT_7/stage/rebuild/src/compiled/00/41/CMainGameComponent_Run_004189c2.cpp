// CMainGameComponent::Run(CGameComponent** next) -- run the main game: start the clocks and event-package I/O, set the presentation interval (or touch the current region), apply the user profile, then loop system update / world tick / frame-time bookkeeping until Quit; hand back the next component, shut down and remember this component
// Leaf: ?Run@CMainGameComponent@@UAE_NPAPAVCGameComponent@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004189C2, `ret 4` after `leave`. Name: Ego_r.pdb and FableWin.pdb.
// Callees: CNetworkClient::WaitForSync 0x004AE9C0 (empty in Fable.exe), GFGetTime 0x009E1BC0, GetCurrentGameTime 0x00416231, BeginInputSaving
//   0x00416268 / BeginInputLoading 0x0041627F, CDisplayManager::ChangePresentationInterval(bool, long, bool) 0x009BFF10, CWorld::PeekWorldMap
//   (slot 13, +0x34), CWorldMap::GetLoadedRegion 0x004FB150 / GetRegion 0x004FC180, CUserProfileManager::Get 0x0040D2A0 / Apply 0x0040BC80,
//   CIEngine::StartNewScene (slot 55, +0xDC), CMemoryAllocator::ConsolidateFreeAreas 0x009F2660 / ClearPerformanceStats 0x009F26B0,
//   CThreadedFileManager::ProcessDirtyDiscError 0x0098E1B0 (empty), GFGetSystemManager 0x009A4EC0, CSystemManager::Update 0x009A6460 (2 = quit,
//   1 = run a frame), CProfileManager::Update 0x009F8C10 (empty), UpdateForcedTickSpeed 0x00417747, CRoughFrameCounter::NewFrame 0x009F8BA0,
//   UpdateRegular 0x004162B5, UpdateAverageFrameDuration 0x00416202, GFLogMemoryUse 0x00415E85, CGameDefinitionManager::Get 0x0044C6B0,
//   CDefinitionManager::ScrambleDefs 0x009AC9E0 (empty), Shutdown 0x004175E5.
// Shape: frame-pointer size unit; the discarded counted copy of the region's definition is made and dropped in place (`inc ; dec ; jne`); the
//   frame start time is read into a local before the second clock call; Running is cleared before *next is stored.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_SCRAMBLEDEFS_DECL
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_SMART_POINTER_ACCESSORS
#define FABLE_RETAIL_CMAINGAMECOMPONENT_EVENTPACKAGES
#define FABLE_RETAIL_CMAINGAMECOMPONENT_UPDATE
#define FABLE_RETAIL_CMAINGAMECOMPONENT_FORCEDTICK               // UpdateForcedTickSpeed and the type of RoughFPSCounter
#define FABLE_RETAIL_CMAINGAMECOMPONENT_GAMETIME
#define FABLE_RETAIL_CMAINGAMECOMPONENT_INPUTRECORDING
#define FABLE_RETAIL_CMAINGAMECOMPONENT_RUN
#define FABLE_RETAIL_CMAINGAMECOMPONENT_WORLD
#define FABLE_RETAIL_CNETWORKCLIENT_UPDATE
#define FABLE_RETAIL_CNETWORKCLIENT_WAITFORSYNC
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CREGION
#define FABLE_RETAIL_CREGION_PREGIONDEF
#define FABLE_RETAIL_CIENGINE
#define FABLE_RETAIL_CDISPLAYENGINE_GET3DENGINE
#define FABLE_RETAIL_CSURFACE
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CPIXELFORMAT
#define FABLE_RETAIL_CDISPLAYMANAGER
#define FABLE_RETAIL_CDISPLAYMANAGER_CREATEDEVICE
#define FABLE_RETAIL_CDISPLAYMANAGER_RESETDEVICE
#define FABLE_RETAIL_CSYSTEMMANAGER
#define FABLE_RETAIL_CSYSTEMMANAGER_PROFILEMANAGER
#define FABLE_RETAIL_CTHREADEDFILE
#define FABLE_RETAIL_CTHREADEDFILE_PROCESS_PASS27
#define FABLE_RETAIL_CTHREADEDFILEMANAGER_PROCESSDIRTYDISCERROR
#define FABLE_RETAIL_CMEMORYALLOCATOR_VARIABLESIZE
#define FABLE_RETAIL_CMEMORYALLOCATOR_CONSOLIDATEFREEAREAS
#define FABLE_RETAIL_CMEMORYALLOCATOR_CLEARPERFORMANCESTATS
#define FABLE_RETAIL_CUSERPROFILEMANAGER_SETTERS                 // declares Apply
#include "fable_string.h"
#include "engine/CMainGameComponent.h"
#include "engine/CWorld.h"
#include "engine/CWorldMap.h"
#include "engine/CRegionDef.h"
#include "engine/CRegion.h"
#include "engine/CIEngine.h"
#include "engine/CDisplayEngine.h"
#include "engine/Direct3D9Types.h"
#include "engine/CDisplayManager.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CSystemManager.h"
#include "engine/CProfileManager.h"
#include "engine/CThreadedFileManager.h"
#include "engine/CUserProfileManager.h"
#include "engine/CMemoryAllocator.h"
#include "engine/GFGetTime.h"
#pragma optimize("s", on)
#pragma optimize("y", off)

void __fastcall GFLogMemoryUse();                  // 0x00415E85
extern CDisplayManager* GPDisplayManager;          // 0x013B8390
extern bool g_LoadEventPackages;                   // 0x013B85F6
extern bool g_SaveEventPackages;                   // 0x013B85F5
extern CWideString GInputFileName;                 // 0x013B865C
extern bool g_PresentationInterval;                // 0x013B8628
extern CGameComponent* GOldGameComponentToDelete;  // 0x013B7D58

bool CMainGameComponent::Run(CGameComponent** next)
{
    Client.WaitForSync();
    GameStartTime = GFGetTime();
    Running = true;
    Quit = false;
    LastRenderFrameStartTime = GetCurrentGameTime();
    if (g_LoadEventPackages)
        BeginInputSaving(GInputFileName);
    else if (g_SaveEventPackages)
        BeginInputLoading(GInputFileName);
    if (g_PresentationInterval)
        GPDisplayManager->ChangePresentationInterval(g_PresentationInterval, 1, true);
    else {
        const CWorld& world = PeekWorld();
        world.PeekWorldMap().GetRegion(world.PeekWorldMap().GetLoadedRegion()).GetPRegionDef();
    }
    CUserProfileManager::Get().Apply();
    PDisplayEngine->Get3DEngine().StartNewScene(12, 20.0f);
    CMemoryAllocator::Get()->ConsolidateFreeAreas();
    CMemoryAllocator::Get()->ClearPerformanceStats();
    while (!Quit) {
        CThreadedFileManager::ProcessDirtyDiscError();
        CurrentFrameStartGameTime = GetCurrentGameTime();
        long result = GFGetSystemManager()->Update();
        if (result == 2)
            Quit = true;
        else if (result == 1) {
            if (GFGetSystemManager()->GetProfileManager())
                GFGetSystemManager()->GetProfileManager()->Update();
            if (ForceUpdateTick)
                UpdateForcedTickSpeed();
            else {
                RoughFPSCounter.NewFrame();
                UpdateRegular();
            }
        }
        double frameStart = CurrentFrameStartGameTime;
        UpdateAverageFrameDuration(GetCurrentGameTime() - frameStart);
        GFLogMemoryUse();
        CGameDefinitionManager::Get().ScrambleDefs(true);
    }
    Running = false;
    *next = NextComponentToRun;
    Shutdown();
    GOldGameComponentToDelete = this;
    return *next != 0;
}
