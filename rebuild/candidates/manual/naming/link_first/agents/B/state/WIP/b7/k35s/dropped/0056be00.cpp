// CTCBoastUI::GlobalUpdate(bool) -- per-frame update of the boast UI
// Leaf: ?GlobalUpdate@CTCBoastUI@@UAEX_N@Z
// Retail 0x0056BE00, 0x23E bytes, `ret 4`. Callees: NUISystem::CManager::GetInstance 0x0041E5F2 (__fastcall; virtual
// slots +0x18, +0x74, +0x94), CTCBase::GetPlayerManager 0x00686D40, CPlayerManager::GetMainPlayer 0x00449970,
// CPlayer::RemoveMode 0x00634190, CCharString(const char*, long) 0x0099EBF0 / copy 0x0099EC30 / dtor 0x0099EAE0,
// CThingSearchTools::GetPFirstThing<CThingFilter_HasScriptName,CThing> 0x0056D050, CGameDefinitionManager::Get
// 0x0044C6B0, CDefinitionManager::GetDefGlobalIndexFromName 0x009AD410, GetDef<CCameraModeDef> 0x0056D0C0, operator
// new 0x00BFEA1A, NCameraModes::CSnapToPoint ctor 0x0056E330, CCountedPointer<CBase>(T*) 0x0056C880 and dtor 0x0056C8D0,
// CGameCameraManager::PushCameraMode 0x006987A0, memmove 0x00BFEAE6, free 0x00BFEA14, CTCBoastUI::Activate 0x0056AD40.
// Layout: retail CTCBoastUI with the 12-byte STLport map/vector (Active +0x18, Components +0x1c, Quitting +0x28,
// AllowedToOpen +0x29, ActivationRequested +0x2a), as the landed 0x0056AC10 / 0x0056A880 model it.
// Name fix (agentNF5 2026-11-10): CPlayer::RemoveMode 0x00634190 takes EPlayerMode (?RemoveMode@CPlayer@@QAEXW4EPlayerMode@@@Z, Ego_r.pdb / FableWin.pdb), was long.
// Model: the shared engine headers with their opt-ins.
#define FABLE_RETAIL_PLAYER_REMOVEMODE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CAIGAMECAMERABASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER_RESET_NOINLINE
#define FABLE_RETAIL_CCAMERA_CTORS
#define FABLE_RETAIL_NCAMERAMODES_CTOOLS_CTOR
#define FABLE_RETAIL_CGAMECAMERAMANAGER_FULL
#define FABLE_RETAIL_CGAMECAMERAMANAGER_PUSHCAMERAMODE
#define FABLE_RETAIL_CGAMECAMERAMANAGER_SCRIPTEDCONTROL
#define FABLE_RETAIL_CGAMECAMERAMANAGER_UPDATETRANSITIONS
#define FABLE_RETAIL_NCAMERAMODES_CBASE_CYLINDER
#define FABLE_RETAIL_SCRIPT_MODULE_SPLINE_UPDATE
#define FABLE_RETAIL_CTCCAMERAPOINTDEFINITIONBASE_VTABLE
#define FABLE_RETAIL_CTCCAMERAPOINTDEFINITIONBASE_POINTTYPES
#define FABLE_RETAIL_NCAMERAMODES_CSCRIPTEDCONTROL_ONINITDIE
#define FABLE_RETAIL_NCAMERAMODES_CSTRINGANDCAGEBASE_ONINITDIE
#define FABLE_RETAIL_NCAMERAMODES_CSTRINGANDCAGE_CONSTRUCT
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CONST_FRONT
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CBASEOBJECT
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_CLEAR_DECL_ONLY
#define FABLE_RETAIL_INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22
#define FABLE_RETAIL_CCATEGORY_ASSIGN_DECL
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_VTABLE
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
#define FABLE_RETAIL_CTCINVENTORYQUESTS_MEMBERS
#define FABLE_RETAIL_CTCINVENTORYQUESTS_OPENPC
#define FABLE_RETAIL_CTCINVENTORYQUESTS_CLOSEINVENTORYPC
#define FABLE_RETAIL_CLIST
#define FABLE_RETAIL_PASS22_SLIDER_PROCESS_EVENT
#define FABLE_RETAIL_CMANAGER
#define FABLE_RETAIL_CMANAGER_MENUCOUNT
#define FABLE_RETAIL_CGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_DISPLAYENGINE
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CDISPLAYENGINE_GET3DENGINE
#define FABLE_RETAIL_CIENGINE
#define FABLE_RETAIL_CINITBASECLASS
#define FABLE_RETAIL_CWORLD_QUESTCOMPLETIONUI
#define FABLE_RETAIL_CUSERPROFILEMANAGER_VOLUME
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER
#define FABLE_RETAIL_CTCBOASTUI
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CQUESTMANAGER_BOASTUI
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_FIRSTTHING
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_FIRSTTHING_BODY
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_STATTYPEFLAGS
#define FABLE_RETAIL_CPLAYERMANAGER
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CMAINGAMECOMPONENT_WORLD
#define FABLE_RETAIL_CMAINGAMECOMPONENT_GETWORLD
#define FABLE_RETAIL_CCOUNTEDPOINTER_CALLED_CTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER_VISIBLE_CALLED_CTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER_VISIBLE_CALLED_DTOR
#include "engine/ETCInterfaceType.h"
#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CGameCameraManager.h"
#include "engine/NCameraModes_CBase.h"
#include "engine/NCameraModes_CScriptedControl.h"
#include "engine/NCameraModes_CStringAndCage.h"
#include "engine/CTCCameraPointGeneralCase.h"
#include "engine/EPlayerMode.h"
#include "engine/CTCBoastUI.h"
#include "engine/CPlayerManager.h"
#include "engine/CPlayer.h"
#include "engine/CMainGameComponent.h"
#include "engine/CWorld.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CThingSearchTools.h"
#include "engine/CThingFilter_HasScriptName.h"
#include "engine/NUISystem_CManager.h"
#include "engine/NUISystem_CComponent.h"
#include "engine/NUISystem_CList.h"
namespace NShape { class CTrack; }

namespace NCameraModes {
class CCameraPointModeBase : public CBase {
protected:
    CCameraPointModeBase(CGameCameraManager& cam_man, const CDefPointer<const CCameraModeDef>& cam_mode_def, const CThing& cam_pt)
        : CBase(cam_man, cam_mode_def), PCameraPoint(&cam_pt) { }
    virtual ~CCameraPointModeBase() {}
public:
    virtual void Update();                                               //  1 0x0084FDC0
    virtual bool IsUseRightStickLookAround() const;                      //  4 0x0056E260
    virtual float GetDefaultFOV() const;                                 // 18 0x0056E270
    virtual void OnInit();                                               // 21 0x0084FEA0
    virtual void OnDie();                                                // 22 0x0084FDB0
    virtual void OnInitLeaf();                                           // 24 0x0056E280
    virtual void OnDieLeaf();                                            // 25 0x0056E290
    virtual CCountedPointer<CSubComponentBase> GetPhysicsMode();          // 26 0x0084FF90
    virtual void UpdateDesiredPos(C3DVector& pos) = 0;                   // 27
    virtual bool IsTrackObservedThing() const;                           // 28 0x0056E2A0
    virtual C3DVector GetLookDirection() const;                          // 29 0x0056E2B0
protected:
    CIntelligentPointer<const CThing> PCameraPoint;                      // +0xa4
    C3DVector Pos;                                                       // +0xac
    float FOV;                                                           // +0xb8
    bool CutInto;                                                        // +0xbc
    bool CutOutOf;                                                       // +0xbd
};
class CSnapToPoint : public CCameraPointModeBase {
public:
    CSnapToPoint(CGameCameraManager& cam_man, const CDefPointer<const CCameraModeDef>& cam_mode_def, const CThing& cam_pt);   // 0x0056E330
    virtual ~CSnapToPoint() {}                                           //  0 ??_G 0x0056E3E0 (stores this vtable, then the base destructor)
    virtual EMode GetModeType() const;                                   //  2 0x0056E380
    virtual void OnInitLeaf();                                           // 24 0x00850700
    virtual void OnDieLeaf();                                            // 25 0x0056E390
    virtual void UpdateDesiredPos(C3DVector& pos);                       // 27 0x008506E0
    virtual bool IsTrackObservedThing() const;                           // 28 0x0056E3A0
    virtual C3DVector GetLookDirection() const;                          // 29 0x0056E3B0
private:
    bool TrackThing;                                                     // +0xc0
    C3DVector LookDirection;                                             // +0xc4
};
}

void CTCBoastUI::GlobalUpdate(bool)
{
    if (Quitting) {
        for (unsigned long i = 0; i < Components.size(); ++i)
            delete Components[i];
        Components.clear();
        NUISystem::CManager::GetInstance()->ClearObservers();
        NUISystem::CManager::GetInstance()->ClearActionParams();
        NUISystem::CList::GetPreviousSelected().clear();
        NUISystem::CManager::GetInstance()->ClearBastardChild();
        Active = false;
        Quitting = false;
        ActivationRequested = false;
        GetPlayerManager().GetMainPlayer().RemoveMode((EPlayerMode)0x20);
    }
    if (ActivationRequested) {
        if (Active) {
            CGameCameraManager* pcam_man = static_cast<CGameCameraManager*>(CMainGameComponent::Get()->GetWorld().GetGameCamera());
            if (pcam_man->GetCameraMode()->GetModeType() != 2) {
                CThing* pcam_point = 0;
                if (CMainGameComponent::Get()->GetWorld().GetThingSearchTools().GetPFirstThing(CThingFilter_HasScriptName("BoastingCamera"), &pcam_point)) {
                    CDefPointer<const CCameraModeDef> pdef;
                    CGameDefinitionManager::Get().GetDef(CGameDefinitionManager::Get().GetDefGlobalIndexFromName("CAMERA_MODE_MODE_NULL"), &pdef);
                    CCountedPointer<NCameraModes::CBase> pmode(new NCameraModes::CSnapToPoint(*pcam_man, pdef, *pcam_point));
                    pcam_man->PushCameraMode(pmode);
                }
            }
        } else if (AllowedToOpen) {
            Activate();
        }
    }
}
