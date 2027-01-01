"""w12/d11.py : 0056be00 on the shared classes"""
import sys; sys.path.insert(0,__file__.rsplit('/',1)[0]); from dlib import *
t=get('0056be00'); head=t[:t.index('enum EPlayerMode;')]
def cut(h,*ls):
    for a,n in ls:
        i=h.index(a); j=i
        for _ in range(n): j=h.index('\n',j)+1
        h=h[:i]+h[j:]
    return h
head=cut(head,('// Port (NFB13 run cam2',7),('// Plan phase 5 (',1),('// Naming wave 18',2),('// Layout: retail CTCBoastUI',2),('// Name fix (agentNF5',1))
head+='''// Port (C_ONE_12D): all classes are the shared ones (CTCBoastUI, CWorld, CGameCameraManager, CSnapToPoint, NUISystem::CManager / CList); the bytes are
//   unchanged. The list at 0x013B8A98 is NUISystem::CList::GPreviousSelected (protected static, std::list<CList*>; all three PDBs).
//   GetPFirstThing 0x0056D050 keeps its visible body (out of line): only then does VC7.1 share the stack words of `point` and `mode`.
'''
SW='''FABLE_RETAIL_CCHARSTRING FABLE_RETAIL_CCOUNTEDPOINTER FABLE_RETAIL_CCOUNTEDPOINTER_CALLED_CTOR FABLE_RETAIL_CCOUNTEDPOINTER_VISIBLE_CALLED_CTOR FABLE_RETAIL_CTCBASE FABLE_RETAIL_CTCBOASTUI FABLE_RETAIL_CTHING FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE FABLE_RETAIL_CTHING_STATEACCESS FABLE_RETAIL_CTHING_STATTYPEFLAGS FABLE_RETAIL_CCLASS FABLE_RETAIL_CCLASSFACTORY
FABLE_RETAIL_DEF_CLASS_BASE FABLE_RETAIL_CDEFINITIONMANAGER FABLE_RETAIL_CRESOURCELIST FABLE_RETAIL_CGAMEDEFINITIONMANAGER FABLE_RETAIL_CMAINGAMECOMPONENT FABLE_RETAIL_CMAINGAMECOMPONENT_WORLD FABLE_RETAIL_CMAINGAMECOMPONENT_GETWORLD
FABLE_RETAIL_CWORLD FABLE_RETAIL_CAIGAMECAMERABASE FABLE_RETAIL_CINTELLIGENTPOINTER FABLE_RETAIL_C2DVECTOR FABLE_RETAIL_CCAMERA_CTORS FABLE_RETAIL_NCAMERAMODES_CTOOLS_CTOR FABLE_RETAIL_CGAMECAMERAMANAGER_FULL FABLE_RETAIL_CGAMECAMERAMANAGER_PUSHCAMERAMODE FABLE_RETAIL_CGAMECAMERAMANAGER_CONST_ACCESSORS FABLE_RETAIL_NCAMERAMODES_CBASE_CYLINDER FABLE_RETAIL_CTHINGSEARCHTOOLS FABLE_RETAIL_CTHINGSEARCHTOOLS_FIRSTTHING FABLE_RETAIL_CTHINGSEARCHTOOLS_FIRSTTHING_BODY FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY
FABLE_RETAIL_CLIST FABLE_RETAIL_PASS22_SLIDER_PROCESS_EVENT FABLE_RETAIL_GAMEOBJECT_VECTOR_POD_GROW FABLE_RETAIL_STLP_MAP FABLE_RETAIL_STLP_LIST FABLE_RETAIL_PLAYER FABLE_RETAIL_PLAYER_REMOVEMODE FABLE_RETAIL_CMANAGER'''.split()
INC='''fable_compiler.h fable_string.h engine/CCountedPointer.h engine/CDefClassBase.h engine/CDefPointer.h engine/CGameDefinitionManager.h engine/CCameraModeDef.h engine/ETCInterfaceType.h engine/CTCBase.h engine/CThing.h engine/CTCBoastUI.h
engine/NUISystem_CManager.h engine/NUISystem_CList.h engine/CThingFilter_HasScriptName.h engine/CThingSearchTools.h engine/CWorld.h engine/CAIGameCameraBase.h engine/CGameCameraManager.h engine/NCameraModes_Types.h engine/NCameraModes_CSnapToPoint.h engine/CMainGameComponent.h engine/CPlayer.h engine/CPlayerManager.h'''.split()
body='''void CTCBoastUI::GlobalUpdate(bool)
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
'''
out('0056be00',head+'\n'.join('#define '+s for s in SW)+'\n'+'\n'.join('#include "%s"'%x for x in INC)+'\n\n'+body)
C='''// Three members of the STLport templates, the bodies of stlport/fable_containers.h (erase with its __copy_ptrs written out), specialised in a size region: GlobalUpdate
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

'''
out('0056be00',head+'\n'.join('#define '+s for s in SW)+'\n'+'\n'.join('#include "%s"'%x for x in INC)+'\n\n'+C+body)
