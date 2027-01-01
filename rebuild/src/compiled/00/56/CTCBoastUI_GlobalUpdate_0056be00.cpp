// Leaf: ?GlobalUpdate@CTCBoastUI@@UAEX_N@Z
// CTCBoastUI::GlobalUpdate(bool) -- per-frame update of the boast UI: a quitting UI deletes its menu components,
// closes the front end, clears the global boast list and drops the player's boast mode; a requested activation
// either snaps the camera to the "BoastingCamera" point (when active and not already in a null camera mode) or opens
// the UI when allowed
// Retail 0x0056BE00, 0x23E bytes, `ret 4`. Callees: NUISystem::CManager::GetInstance 0x0041E5F2 (__fastcall; virtual
// slots +0x18, +0x74, +0x94), CTCBase::GetPlayerManager 0x00686D40, CPlayerManager::GetMainPlayer 0x00449970,
// CPlayer::RemoveMode 0x00634190, CCharString(const char*, long) 0x0099EBF0 / copy 0x0099EC30 / dtor 0x0099EAE0,
// CThingSearchTools::GetPFirstThing<CThingFilter_HasScriptName,CThing> 0x0056D050, CGameDefinitionManager::Get
// 0x0044C6B0, CDefinitionManager::GetDefGlobalIndexFromName 0x009AD410, GetDef<CCameraModeDef> 0x0056D0C0, operator
// new 0x00BFEA1A, NCameraModes::CSnapToPoint ctor 0x0056E330, CCountedPointer<CBase>(T*) 0x0056C880 and dtor 0x0056C8D0,
// CGameCameraManager::PushCameraMode 0x006987A0, memmove 0x00BFEAE6, free 0x00BFEA14, CTCBoastUI::Activate 0x0056AD40.
// Port (C_ONE_12D): all classes are the shared ones (CTCBoastUI, CWorld, CGameCameraManager, CSnapToPoint, NUISystem::CManager / CList); the bytes are
//   unchanged. The list at 0x013B8A98 is NUISystem::CList::GPreviousSelected (protected static, std::list<CList*>; all three PDBs).
//   GetPFirstThing 0x0056D050 keeps its visible body (out of line): only then does VC7.1 share the stack words of `point` and `mode`.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER_CALLED_CTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER_VISIBLE_CALLED_CTOR
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBOASTUI
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_STATTYPEFLAGS
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_WORLD
#define FABLE_RETAIL_CMAINGAMECOMPONENT_GETWORLD
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CAIGAMECAMERABASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CCAMERA_CTORS
#define FABLE_RETAIL_NCAMERAMODES_CTOOLS_CTOR
#define FABLE_RETAIL_CGAMECAMERAMANAGER_FULL
#define FABLE_RETAIL_CGAMECAMERAMANAGER_PUSHCAMERAMODE
#define FABLE_RETAIL_CGAMECAMERAMANAGER_CONST_ACCESSORS
#define FABLE_RETAIL_NCAMERAMODES_CBASE_CYLINDER
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_FIRSTTHING
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_FIRSTTHING_BODY
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY
#define FABLE_RETAIL_CLIST
#define FABLE_RETAIL_PASS22_SLIDER_PROCESS_EVENT
#define FABLE_RETAIL_GAMEOBJECT_VECTOR_POD_GROW
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_PLAYER_REMOVEMODE
#define FABLE_RETAIL_CMANAGER
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CDefClassBase.h"
#include "engine/CDefPointer.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CCameraModeDef.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCBase.h"
#include "engine/CThing.h"
#include "engine/CTCBoastUI.h"
#include "engine/NUISystem_CManager.h"
#include "engine/NUISystem_CList.h"
#include "engine/CThingFilter_HasScriptName.h"
#include "engine/CThingSearchTools.h"
#include "engine/CWorld.h"
#include "engine/CAIGameCameraBase.h"
#include "engine/CGameCameraManager.h"
#include "engine/NCameraModes_Types.h"
#include "engine/NCameraModes_CSnapToPoint.h"
#include "engine/CMainGameComponent.h"
#include "engine/CPlayer.h"
#include "engine/CPlayerManager.h"

// Three members of the STLport templates, the bodies of stlport/fable_containers.h (erase with its __copy_ptrs written out), specialised in a size region: GlobalUpdate
// expands all three (speed code), and the copies this file keeps are then the size code of their homes 0x00485AA7 (vector::erase),
// 0x00485D25 (vector::clear) and 0x004855A3 (_List_base::clear). The sibling 0x00625ED0 does the same for the tree's clear 0x00593235.
namespace std {
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
template<> inline vector<NUISystem::CComponent*>::iterator vector<NUISystem::CComponent*>::erase(iterator first, iterator last)
{
    iterator result = (iterator)__copy_trivial(last, this->_M_finish, first);
    _Destroy(result, this->_M_finish);
    this->_M_finish = result;
    return first;
}
template<> inline void vector<NUISystem::CComponent*>::clear() { erase(begin(), end()); }
template<> inline void _List_base<NUISystem::CList*, allocator<NUISystem::CList*> >::clear()
{
    _List_node<NUISystem::CList*>* cur = (_List_node<NUISystem::CList*>*)_M_node._M_data->_M_next;
    while (cur != _M_node._M_data) {
        _List_node<NUISystem::CList*>* tmp = cur;
        cur = (_List_node<NUISystem::CList*>*)cur->_M_next;
        _M_node.deallocate(tmp, 1);
    }
    _M_node._M_data->_M_next = _M_node._M_data;
    _M_node._M_data->_M_prev = _M_node._M_data;
}
#ifdef _MSC_VER
#pragma optimize("", on)
#endif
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
        GetPlayerManager().GetMainPlayer().RemoveMode(PLAYER_MODE_BOAST_UI);
    }
    if (ActivationRequested) {
        if (Active) {
            CGameCameraManager* camera = static_cast<CGameCameraManager*>(CMainGameComponent::Get()->GetWorld().GetGameCamera());
            if (camera->GetCameraMode()->GetModeType() != NCameraModes::CAMERA_MODE_SNAP_TO_POINT) {
                CThing* point = 0;
                if (CMainGameComponent::Get()->GetWorld().PeekThingSearchTools().GetPFirstThing(CThingFilter_HasScriptName("BoastingCamera"), &point)) {
                    CDefPointer<const CCameraModeDef> def;
                    CGameDefinitionManager::Get().GetDef(CGameDefinitionManager::Get().GetDefGlobalIndexFromName("CAMERA_MODE_MODE_NULL"), &def);
                    CCountedPointer<NCameraModes::CBase> mode(new NCameraModes::CSnapToPoint(*camera, def, *point));
                    camera->PushCameraMode(mode);
                }
            }
        } else if (AllowedToOpen) {
            Activate();
        }
    }
}
