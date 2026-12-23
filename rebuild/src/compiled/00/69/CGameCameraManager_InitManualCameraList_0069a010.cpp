// CGameCameraManager::InitManualCameraList() -- rebuild the manual camera list from the manager def's CameraList mode indices (each def that loads is pushed), then point the current and initial list iterators at the previously selected mode's new position, else at the def's InitialMode
// Leaf: ?InitManualCameraList@CGameCameraManager@@AAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0069A010, 400 bytes (389 without padding), thiscall, plain `ret`. Ego_r.pdb
//   `?InitManualCameraList@CGameCameraManager@@AAEXXZ` (private); called from CGameCameraManager::SetCameraManagerDef 0x0069A850
//   right after PDef is replaced (followed by InitSpecialCameraList 0x0069A1A0).
// Callees: the current mode def's virtual slot 10 (+0x28, a CDefString returned through a hidden pointer; descriptive name
//   GetDefName), CDefStringTable::GetString(CDefString) 0x009D49B0 on GDefStringTable 0x013CA828, CDefinitionManager::
//   GetDefGlobalIndexFromName 0x009AD410 (on World->DefinitionManager, +0x74 -> +0x10), CCharString::~CCharString 0x0099EAE0,
//   STLport __copy<CDefPointer<const CCameraModeDef>*, .., int> 0x0069CB80 and __destroy_aux 0x0069D2B0 (the inline
//   vector::clear = erase(begin(), end())), CDefinitionManager::GetDef<CCameraModeDef> 0x0056D0C0 (COMDAT-folded, catalog
//   "GetDef<CThingPhysicalSwitchDef>"), vector<CDefPointer<const CCameraModeDef> >::_M_insert_overflow 0x0069DBB0 (the inline
//   push_back's growth path).
// Label: catalog "CGameCameraManager_PopulateSwitchList" -- this is CGameCameraManager::InitManualCameraList (PDB name; it
//   writes CameraList +0x108 / CameraListIndex +0x114 / InitialModeCameraListIndex +0x118 from CCameraManagerDef::CameraList).
// Layout: retail CGameCameraManager World +0x74, CameraList +0x108 (12-byte STLport vector), CameraListIndex +0x114,
//   InitialModeCameraListIndex +0x118, PDef +0x134 (as the 0x00699BF0 destructor model); retail CCameraManagerDef CameraList
//   +0x3c, SpecialityCameraList +0x48, InitialMode +0x54 (Ego_r +0x40/+0x50/+0x60 with 16-byte vectors); CWorld
//   DefinitionManager +0x10.
// Shape: the def pointee keeps its count at +4 (`dec [ecx+4] ; jne ; call [vt+4]`). GetDef and _M_insert_overflow are template
//   members compiled in this TU: same-TU noinline stand-ins leave the loop's CDefPointer uncaptured, so its object stays in ecx
//   from the push_back copy / reload into the release. The previous mode's name is a NAMED block-scope CCharString (its slot is
//   reused by the loop index; the returned eax is not reused for the push); the CDefString temporary shares the default index
//   slot. defaultIndex is declared before initialIndex (store order and slots), the copy constructor reads the source object
//   once, the loop value *it is a local (ebp), and the final index is the `initialIndex < 0 ? defaultIndex : initialIndex`
//   ternary stored through the chain `CameraListIndex = InitialModeCameraListIndex = ...` (+0x118 first).
// Name fix (agentNF5 2026-11-10): CDefStringTable::GetString 0x009D49B0 is ?GetString@CDefStringTable@@QBE?AVCCharString@@J@Z (Ego_r.pdb / FableWin.pdb): const, takes the long table index (the CDefString's one word).
// Ported onto the shared headers (opt-ins of 0x00698E40): GetDef and _M_insert_overflow are the real template bodies, no stand-ins.
#define FABLE_RETAIL_CTHING_ISDEAD_DIRECT
#define FABLE_RETAIL_CGAMECAMERAMANAGER_HEIGHTLIMITS_PASS24
#define FABLE_RETAIL_CGAMECAMERAMANAGER_SCRIPTEDCONTROL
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

void CGameCameraManager::InitManualCameraList()
{
    const CGameDefinitionManager& defManager = World.PeekDefinitionManager();
    long currentMode = -1;
    if (CameraListIndex != CameraList.end()) {
        CCharString name = (*CameraListIndex)->GetInstantiationName().GetString();
        currentMode = defManager.GetDefGlobalIndexFromName(name);
    }
    CameraList.clear();
    long defaultIndex = -1;
    long initialIndex = -1;
    long index = 0;
    for (std::vector<long>::const_iterator it = PDef->CameraList.begin(); it != PDef->CameraList.end(); ++it) {
        long mode = *it;
        CDefPointer<const CCameraModeDef> modeDef;
        if (defManager.GetDef(mode, &modeDef)) {
            CameraList.push_back(modeDef);
            if (mode == currentMode)
                initialIndex = index;
            if (mode == PDef->InitialMode)
                defaultIndex = index;
        }
        ++index;
    }
    CameraListIndex = InitialModeCameraListIndex = CameraList.begin() + (initialIndex < 0 ? defaultIndex : initialIndex);
}
