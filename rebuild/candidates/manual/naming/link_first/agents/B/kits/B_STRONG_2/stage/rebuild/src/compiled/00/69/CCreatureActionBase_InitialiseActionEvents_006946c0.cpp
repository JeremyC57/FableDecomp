// CCreatureActionBase::InitialiseActionEvents() -- unless the editor is active, for each embedded event name of the action's animation look up the registered action event by the name's first word, allocate a copy at (anim delay + frames-per-second * event time) for the creature and the current game camera's camera manager, and keep it in ActionEvents when it accepts the full name
// Leaf: ?InitialiseActionEvents@CCreatureActionBase@@AAEXXZ
// Naming wave 18: the global stand-in g_FramesPerSecond (0x01375550) is the protected static long CMainGameComponent::ConstantFPS, read through the
//   inline static accessor GetConstantFPS() as retail code outside the class does (name-only: the bytes are unchanged).
// Naming wave 18: the global stand-in g_pMainGameComponent (0x013B86A0) is the protected static CMainGameComponent::PMainGameComponent, read through the
//   inline static accessor Get() as retail code outside the class does (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) @ 0x006946C0, 455 bytes (+int3), thiscall, `and esp,-8` frame, plain `ret`. Ego_r.pdb
//   ?InitialiseActionEvents@CCreatureActionBase@@AAEXXZ (private).
// Callees: CMainGameComponent::IsEditorActive (vtable slot 9 on CMainGameComponent::Get() 0x013B86A0, manifest label at the slot
//   target 0x004197B0); CBaseIntelligentPointer::GetPItem 0x00A01B50; CThing::GetWorld 0x004C7AA0 ([g_pThingManager]+0x24);
//   CWorld::GetGameCamera() (inline, PCurrentGameCamera +0x34) -> GetCameraManager(CGameCameraManager**) (slot 9, Ego_r.pdb
//   ?GetCameraManager@CGameCameraManager@@UAE_NPAPAV1@@Z); CCreatureActionBase virtual slots 6 (GetAnimDelayTime) / 7
//   (animation index); NAnimationEvents::GetGameEventManager 0x006F90B0; CManager::GetEventNames 0x006F9B20 /
//   GetEventTimeInSeconds 0x006F9790; CCharString::FindCharPos 0x0099E5A0 / GetSubString 0x0099EC70 / ~CCharString 0x0099EAE0;
//   the RegisteredActionEvents map lookup 0x00696340 (static map 0x013BA8BC); CActionEventBase::Alloc (slot 3) /
//   SetDataFromString (slot 4); CCountedPointer<CActionEventBase>::Reset 0x00695A00; the ActionEvents push_back 0x00696FE0;
//   _ftol 0x00BFEA70, free 0x00BFEA14, operator delete 0x00BFE9BC; frames-per-second global 0x01375550.
// Layout: engine/CCreatureActionBase.h (PCreature +0x08, ActionEvents +0x84, the static RegisteredActionEvents map of both PDBs).
// Shape: the bodies of BOTH out-of-line callees that take the event are visible: CCountedPointer::Reset (0x00695A00) and vector::push_back
//   (0x00696FE0, FABLE_RETAIL_STLP_VECTOR_PUSHBACK_NOINLINE). With them VC7.1 knows the event's Info after the calls, and the inline
//   ~CCountedPointer at the loop end loads Info straight into edi and tests the `dec [edi]` flags, as retail. The inline
//   CWorld::GetGameCamera() accessor gives the camera chain's ecx/eax roles (the direct member read swapped them).
//   The map lookup is map::find with the declaration-only _M_find (owner decision D1): the out-of-line 0x00696340 call.
// Names (objdump-checked): ?InitialiseActionEvents@CCreatureActionBase@@AAEXXZ, ?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ,
//   ?GetWorld@CThing@@IAEAAVCWorld@@XZ (non-const: the result calls the non-const GetGameCamera; PeekWorld is the const twin),
//   ?GetGameEventManager@NAnimationEvents@@YIAAVCManager@1@XZ (probable: Ego_r has Game/Sound twins of this shape),
//   NAnimationEvents::CManager::GetEventNames / GetEventTimeInSeconds (Ego_r QBE spellings).
#define FABLE_RETAIL_CANIMSET_TYPE
#define FABLE_RETAIL_CANIMSET_STRAFE_ACCESSORS_PASS24
#define FABLE_RETAIL_UPDATE_ACTION_ANIMATION_PASS29
#define FABLE_RETAIL_CTHING_PEEKWORLD_FRIEND_CREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_UPDATEANIM
#define FABLE_RETAIL_CCREATUREACTIONBASE_PEEKWORLD
#define FABLE_RETAIL_CTHINGCREATUREBASE_UPDATEANIMATION
#define FABLE_RETAIL_CANIMATETHING_SETASFINISHED
#define FABLE_RETAIL_CANIMATETHING_REMOVE_COMBINATION_CALL_PASS24
#define FABLE_RETAIL_LOOK_HEAD_ANIM
#define FABLE_RETAIL_CANIMINIT_STRAFE_CALLED_PASS24
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_HELPERNAMES
#define FABLE_RETAIL_CCHARSTRING_STARTSWITH
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CWORLD_MESH_BANK
#define FABLE_RETAIL_CWORLD_PEEKMESHBANK
#define FABLE_RETAIL_CMESHDATABANK_PEEKANIMATION
#define FABLE_RETAIL_C3DANIMATIONINFO_LOADING
#define FABLE_RETAIL_CANIMATIONENTRY
#define FABLE_RETAIL_CANIMATIONENTRY_GETFLAGS
#define FABLE_RETAIL_CTHING_MANAGERACCESS
#define FABLE_RETAIL_CANIMATETHING_MAINANIM
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_ISDEAD_DIRECT
#define FABLE_RETAIL_CTHING_GETTC_DONOR_NAMES_PASS23
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_EDITOR
#define FABLE_RETAIL_CCHARSTRING_SUBSTRING
#define FABLE_RETAIL_CAIGAMECAMERABASE
#define FABLE_RETAIL_STLP_TREE_MFIND_DECL
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_NOINLINE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#define FABLE_RETAIL_CCOUNTEDPOINTER_RESET_NOINLINE
#include "fable_string.h"
#include "engine/CDefClassBase.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CAnimationEntry.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CWorld.h"
#include "engine/CMainGameComponent.h"
#include "engine/CAnimInit.h"
#include "engine/CAnimSet.h"
#include "engine/CAnimateThing.h"
#include "engine/CTCAnimationComplex.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"
#include "engine/CMeshDataBank.h"
#include "engine/C3DAnimationInfo.h"
#include "engine/NAnimationEvents_CManager.h"
#include "engine/GFLimit.h"
#include "engine/CAIGameCameraBase.h"
#include "engine/NCreatureActionEvents.h"
#include "stlport/fable_map.h"
void CCreatureActionBase::InitialiseActionEvents()
{
    if (CMainGameComponent::Get()->IsEditorActive())
        return;
    CGameCameraManager* camera_manager;
    PCreature->GetWorld().GetGameCamera()->GetCameraManager(&camera_manager);
    long animation = GetAnimationIndex();
    if (animation <= 0)
        return;
    long frames_per_second = CMainGameComponent::GetConstantFPS();
    NAnimationEvents::CManager& manager = NAnimationEvents::GetGameEventManager();
    std::vector<CCharString> names;
    manager.GetEventNames(animation, names);
    for (std::vector<CCharString>::iterator it = names.begin(); it != names.end(); ++it) {
        long end = it->FindCharPos(' ');
        if (end == -1)
            end = it->GetLength();
        CCharString hook = it->GetSubString(0, end);
        std::map<CCharString, CCountedPointer<NCreatureAction::CActionEventBase> >::iterator node = RegisteredActionEvents.find(hook);
        if (node != RegisteredActionEvents.end()) {
            float seconds = manager.GetEventTimeInSeconds(animation, *it);
            long frame = (long)(GetAnimDelayTime() + frames_per_second * seconds);
            NCreatureAction::CActionEventBase* prototype = (*node).second.Get();
            CCountedPointer<NCreatureAction::CActionEventBase> event;
            event.Reset(prototype->Alloc(frame, *PCreature.operator->(), *camera_manager));
            if (event->SetDataFromString(*it))
                ActionEvents.push_back(event);
        }
    }
}
