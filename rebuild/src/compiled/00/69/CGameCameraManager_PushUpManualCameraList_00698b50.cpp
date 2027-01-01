// CGameCameraManager::PushUpManualCameraList() -- manual camera control: while the observed thing is alive and no script module is pending or running, step the camera-list index back one mode (error sound at the start of the list, push-up sound otherwise)
// Leaf: ?PushUpManualCameraList@CGameCameraManager@@QAEXXZ
// Retail: Fable.exe @ 0x00698B50, 218 bytes. Ego_r: ?PushUpManualCameraList@CGameCameraManager@@QAEXXZ (sibling PushDown 0x00698C30 landed).
//   Callees: CBaseIntelligentPointer::GetPItem 0x00A01B50, PreparePendingMode 0x00698840, CCharString(const char*, long) / dtor,
//   the anonymous-namespace PlayCameraSoundThroughObservedThing 0x00698A30 (fastcall).
// Shape: retail loads the list's begin into ecx before the index (mov ecx,[esi+108h] ; mov eax,[esi+114h] ; cmp eax,ecx): the begin
//   iterator is a materialised temporary compared by const reference, as an iterator object's operator==(const iterator&) does. With
//   STLport 4.6's pointer iterator that is "iterator const& first = CameraList.begin(); if (CameraListIndex == first)"; comparing
//   begin() directly folds it into the memory operand (216v218, ChatGPT pass 10).
// PlayCameraSoundThroughObservedThing 0x00698B20 (game_camera_manager.cpp 158-160 in FableWin.pdb) is in place here at 0x00698C07..0x00698C18. It is an ordinary
//   function in retail. FABLE_FORCEINLINE: with plain inline VC7.1 calls it here (221 bytes, Fable.exe 218). The row of 0x00698B20 is this unit.
#define FABLE_RETAIL_CGAMECAMERAMANAGER_HEIGHTLIMITS_PASS24
#define FABLE_RETAIL_CGAMECAMERAMANAGER_SCRIPTEDCONTROL
#define FABLE_RETAIL_CGAMECAMERAMANAGER_PUSHZTARGETMODE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_PEEKDEFINITIONMANAGER
#define FABLE_RETAIL_CAIGAMECAMERABASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CGAMECAMERAMANAGER_FULL
#define FABLE_RETAIL_NCAMERAMODES_CTOOLS_CTOR
#define FABLE_RETAIL_CCAMERA_CTORS
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CGAMECAMERAMANAGER_OBSERVEDTHINGSOUND
#include "fable_string.h"
#include "engine/CThingGameObject.h"
#include "engine/CWorld.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CGameCameraManager.h"
#include "engine/CCameraManagerDef.h"
#include "engine/NCameraModes_CScriptModuleBase.h"
#include "fable_compiler.h"
namespace { void FABLE_FASTCALL PlayCameraSoundThroughObservedThing(const CThing* thing, const CCameraManagerDef& def, const CCharString& sound); }   // 0x00698A30

FABLE_FORCEINLINE void CGameCameraManager::PlayCameraSoundThroughObservedThing(const CCharString& name) const
{
    ::PlayCameraSoundThroughObservedThing(PObservedThing.Get(), *PDef, name);
}

void CGameCameraManager::PushUpManualCameraList()
{
    BlockModeChange = false;
    UsingCameraManually = true;
    if (PObservedThing.Get() && !PObservedThing->IsDead()) {
        if (!PPendingScriptModule.Get()) {
            if (!PCurrentScriptModule.Get() || PCurrentScriptModule->IsFinished()) {
                std::vector<CDefPointer<const CCameraModeDef> >::iterator const& first = CameraList.begin();
                if (CameraListIndex == first) {
                    CCharString sound("CAMERA_LIST_PUSH_ERROR");
                    PlayCameraSoundThroughObservedThing(sound);
                } else {
                    --CameraListIndex;
                    PreparePendingMode(*CameraListIndex);
                    CCharString sound("CAMERA_LIST_PUSH_UP");
                    PlayCameraSoundThroughObservedThing(sound);
                }
            }
        }
    }
}
