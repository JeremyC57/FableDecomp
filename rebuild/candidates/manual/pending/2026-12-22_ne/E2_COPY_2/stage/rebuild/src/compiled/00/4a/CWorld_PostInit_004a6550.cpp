// CWorld::PostInit(CDisplayEngine& displayEngine) -- second-stage world set-up with loading-screen progress: create the atmos processor, the game script interface, the script info manager (and initialise it), the global quest manager, hand the world to the 3D engine, create the music manager, then refresh the sound manager's ambient/music/voice categories
// Leaf: ?PostInit@CWorld@@UAEXAAVCDisplayEngine@@@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) @ 0x004A6550, 623 bytes (+ int3 padding), `ret 4` (virtual; FableWin.pdb / Ego_r.pdb
//   ?PostInit@CWorld@@UAEXAAVCDisplayEngine@@@Z).
// Sound manager (agentSND2, 2026-11-10): PSoundManager is the shared engine/CASoundManager.h one; the local CASoundManager model is gone and its slots carry the header names (RefreshCategory -> SetGainFader slot 46).
// Callees: CCharString 0x0099EBF0 / 0x0099EAE0, NProfileTimer::StartProfile 0x009D8240 and NProgressDisplay::DisplayProgress
//   0x009E9F40 (both __fastcall), operator new 0x00BFEA1A; ctors CAtmosProcess 0x006B1960 (0x20 bytes), CGameScriptInterface
//   0x006E7740 (0x50), CScriptInfoManager 0x00CB5C70 (0x20) + Init 0x00CB5D80, CQuestManager 0x004B4590 (0xb4), CMusicManager
//   0x006BE300 (0x40); CCountedPointer<T>::Reset(T*) out of line per type: CAtmosProcess 0x004AB300, CScriptInfoManager
//   0x004AB370, CQuestManager 0x004A9A10 (on the global counted pointer @ 0x013B89FC), CMusicManager 0x004AE650;
//   CDisplayEngine::Get3DEngine (inline, Engine3D +0x2c) then virtual CIEngine::SetWorld (slot 7);
//   g_pSoundManager 0x013B8394 slot 46 (no PDB symbol; descriptive SetGainFader(long, float, float)).
//   Literals "Init Atmos" 0x012390C0, "Init Atmos Processor" 0x012390A8, "Init Scripts" 0x01239098, "Engine Set World"
//   0x01239084, "Init Music Manager" 0x01239070.
// Layout: Ego_r.pdb CWorld (Component +8, PlayerManager +0xc, DefinitionManager +0x10, PAtmosProcessor +0x24,
//   PGameScriptInterface +0x38, PScriptInfoManager +0x58, PMusicManager +0x6c; CIDrawWorld base +4).
// Name fix (agentNF7 2026-11-10): 0x013B89FC bound as the PDB's CTBaseSingletonNoDefaultAlloc<CQuestManager>::PClass through the shared engine/CTBaseSingletonNoDefaultAlloc.h (was a private stand-in global).
class CCharString {
public:
    void* PStringData;
    CCharString(const char* text, long length = -1);   // 0x0099EBF0
    ~CCharString();                                    // 0x0099EAE0
};
namespace NProfileTimer { void __fastcall StartProfile(const CCharString& name, long level); }                    // 0x009D8240
namespace NProgressDisplay { void __fastcall DisplayProgress(const CCharString& text, float progress, bool a, bool b); }   // 0x009E9F40

inline void* operator new(unsigned int, void* where) { return where; }
class CMainGameComponent;
class CPlayerManager;
class CGameDefinitionManager;
#define FABLE_RETAIL_CCOUNTEDPOINTER_RESET_DECL_ONLY   // only declared: Reset is 0x004AB300, 0x004AB370, 0x004A9A10, 0x004AE650 (CAtmosProcess, CScriptInfoManager, CQuestManager, CMusicManager)
#include "engine/CCountedPointer.h"
class CWorld;
class CDisplayEngine;

class CIDrawWorld {
public:
    virtual void DrawWorld() = 0;
};
#include "engine/CBaseClassNonCopyable.h"               // shared header (was a local copy; CASoundManager.h includes it)

class CAtmosProcess { unsigned char _body[0x20]; public: CAtmosProcess(); /* 0x006B1960 */ };
class CScriptInfoManager { unsigned char _body[0x20]; public: CScriptInfoManager(); /* 0x00CB5C70 */ void Init(); /* 0x00CB5D80 */ };
class CMusicManager { unsigned char _body[0x40]; public: CMusicManager(); /* 0x006BE300 */ };
class CGameScriptInterface {
public:
    virtual ~CGameScriptInterface();
    unsigned char _body[0x50 - 4];
    CGameScriptInterface(CMainGameComponent& component, const CGameDefinitionManager& definitions, CWorld& world,
                         CPlayerManager& players, CDisplayEngine& displayEngine);   // 0x006E7740
};
class CQuestManager {
    unsigned char _body[0xb4];
public:
    CQuestManager(CWorld& world, CScriptInfoManager& scriptInfo, CGameScriptInterface& gameScript);   // 0x004B4590
};

template <class T> class scoped_ptr {
public:
    T* ptr;
    void reset(T* p = 0)
    {
        T* old = ptr;
        ptr = p;
        if (old)
            delete old;
    }
    T& operator*() const { return *ptr; }
};
#define FABLE_RETAIL_SINGLETON_SET
#include "engine/CTBaseSingletonNoDefaultAlloc.h"     // 0x013B89FC = CTBaseSingletonNoDefaultAlloc<CQuestManager>::PClass (private; FableWin public static Set)

class CIEngine {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual void v06();
    virtual void SetWorld(const CIDrawWorld* world);   // slot 7 (+0x1c)
};
class CDisplayEngine {
public:
    unsigned char _pad[0x2c];
    CIEngine* Engine3D;                                // +0x2c
    CIEngine& Get3DEngine() { return *Engine3D; }
};
#include "engine/CASoundManager.h"

class CWorld : public CBaseClassNonCopyable, public CIDrawWorld {
public:
    CMainGameComponent* Component;                     // +0x08
    CPlayerManager* PlayerManager;                     // +0x0c
    CGameDefinitionManager* DefinitionManager;         // +0x10
    void* PWorldMap;                                   // +0x14
    void* PEnvironment;                                // +0x18
    void* PGameTimeManager;                            // +0x1c
    void* PThingSearchTools;                           // +0x20
    CCountedPointer<CAtmosProcess> PAtmosProcessor;    // +0x24
    void* PGameCamera;                                 // +0x2c
    void* PGameCameraManager;                          // +0x30
    void* PCurrentGameCamera;                          // +0x34
    scoped_ptr<CGameScriptInterface> PGameScriptInterface;   // +0x38
    void* PMainMeshBank[2];                            // +0x3c
    void* PAnimationManager;                           // +0x44
    void* PNavigationManager;                          // +0x48
    void* PThingCombatManager;                         // +0x4c
    void* PThingManager;                               // +0x50
    void* PFactionManager;                             // +0x54
    CCountedPointer<CScriptInfoManager> PScriptInfoManager;  // +0x58
    void* PMessageEventManager[2];                     // +0x60
    void* PBulletTimeManager;                          // +0x68
    CCountedPointer<CMusicManager> PMusicManager;      // +0x6c
    virtual void DrawWorld();
    virtual void PostInit(CDisplayEngine& displayEngine);
};

void CWorld::PostInit(CDisplayEngine& displayEngine)
{
    NProfileTimer::StartProfile("Init Atmos", 0);
    NProgressDisplay::DisplayProgress("Init Atmos Processor", -1.0f, false, false);
    PAtmosProcessor.Reset(new CAtmosProcess);
    NProfileTimer::StartProfile("Init Scripts", 0);
    NProgressDisplay::DisplayProgress("Init Scripts", -1.0f, false, false);
    PGameScriptInterface.reset(new CGameScriptInterface(*Component, *DefinitionManager, *this, *PlayerManager, displayEngine));
    PScriptInfoManager.Reset(new CScriptInfoManager);
    PScriptInfoManager->Init();
    CTBaseSingletonNoDefaultAlloc<CQuestManager>::Set(new CQuestManager(*this, *PScriptInfoManager, *PGameScriptInterface));
    NProfileTimer::StartProfile("Engine Set World", 0);
    NProgressDisplay::DisplayProgress("Engine Set World", -1.0f, false, false);
    displayEngine.Get3DEngine().SetWorld(this);
    NProfileTimer::StartProfile("Init Music Manager", 0);
    NProgressDisplay::DisplayProgress("Init Music Manager", -1.0f, false, false);
    PMusicManager.Reset(new CMusicManager);
    if (PSoundManager) {
        PSoundManager->SetGainFader(0x10, 0, 0);
        PSoundManager->SetGainFader(0x40, 0, 0);
        PSoundManager->SetGainFader(0x80, 0, 0);
    }
}