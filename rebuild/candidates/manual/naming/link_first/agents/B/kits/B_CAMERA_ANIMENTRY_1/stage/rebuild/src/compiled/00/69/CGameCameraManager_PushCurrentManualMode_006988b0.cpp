// CGameCameraManager::PushCurrentManualMode() -- switch to manual camera use (UsingCameraManually set, BlockModeChange cleared); while an observed thing is alive, no script module is pending and the current script module (if any) allows it, prepare the camera-list mode under CameraListIndex as the pending mode and rewind SpecialCameraListIndex
// Leaf: ?PushCurrentManualMode@CGameCameraManager@@QAEXXZ
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCountedPointer members m_pObject->Data, m_pCount->Info are the header CCountedPointer's (same offsets).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006988B0, length 147 bytes (+ int3 padding).
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (twice, on PObservedThing), the current script module's virtual slot 2
// (+8, a bool), CGameCameraManager::PreparePendingMode(CDefPointer<const CCameraModeDef>) @ 0x00698840 (by-value copy built in its
// argument slot), the def's virtual slot 1 (Destroy, tail jump).
// Layout: retail CGameCameraManager (PDB names; retail offsets as the landed SetCameraManagerDef 0x0069A850 and this chunk's
// SetGameScriptedCameraMode / ReleaseScriptedControl): PCurrentScriptModule +0xd4, PPendingScriptModule +0xdc, PObservedThing +0x100,
// CameraListIndex +0x114, SpecialCameraList +0x11c, SpecialCameraListIndex +0x128, UsingCameraManually +0x12c, BlockModeChange +0x12d.
// Shape: the IS_THING_ALIVE idiom on PObservedThing (address kept in edi); `CDefPointer def = *CameraListIndex;` is a named local
// (add-ref `inc [edi+4]`) copied again into the by-value argument (`push ecx ; mov eax,esp ; mov [eax],edi`); its destructor
// releases with `dec [edi+4] ; jne` and tail-jumps the virtual Destroy.
#define FABLE_RETAIL_CTHING_ISDEAD_DIRECT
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
#define FABLE_RETAIL_CGAMECAMERAMANAGER_SETCAMERAMANAGERDEF_MODES
#define FABLE_RETAIL_CCAMERAMODEDEF_CYLINDER
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26
#define FABLE_RETAIL_STLP_COPY
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_STLP_DESTROY_FASTCALL
#include "fable_string.h"
#include "engine/CThingGameObject.h"
#include "engine/CDefString.h"
#include "engine/CWorld.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CGameCameraManager.h"
#include "engine/CCameraManagerDef.h"
#include "engine/NCameraModes_CScriptModuleBase.h"
#include "engine/CCameraModeDef.h"

void CGameCameraManager::PushCurrentManualMode()
{
    BlockModeChange = false;
    UsingCameraManually = true;
    if (PObservedThing.Get() && !PObservedThing.Get()->IsDead()) {
        if (!PPendingScriptModule.Data) {
            if (!PCurrentScriptModule.Data || PCurrentScriptModule.Data->IsFinished()) {
                CDefPointer<const CCameraModeDef> def = *CameraListIndex;
                PreparePendingMode(def);
                SpecialCameraListIndex = SpecialCameraList.begin();
            }
        }
    }
}
