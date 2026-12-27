// CGameCameraManager::~CGameCameraManager() -- the camera manager's destructor: clear the three camera-list iterators and the default camera-mode def, then destroy the debug-point list, the registered-mode map, the def pointers, both camera lists, the observed thing, the quake list, the script-module / mode counted pointers, the camera-point list and the tools' scan list
// Leaf: ??1CGameCameraManager@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00699BF0, 624 bytes (610 without padding), thiscall `ret`. Vtables: CGameCameraManager
//   0x0125C754 (rtti-vtables.tsv), CAIGameCameraBase 0x0125C1F4 (the inline base dtor's store at the end).
// Callees: _List_base<pair<C3DVector, CRGBColour> >::~_List_base 0x0069CDB0 (DebugPoints, out of line), _Rb_tree::_M_erase
//   0x0069D3D0 (RegisteredModes), __destroy_aux(CDefPointer<const CCameraModeDef>*, .., const __false_type&) 0x0069D2B0
//   (__fastcall, SpecialCameraList and CameraList), CBaseIntelligentPointer::~CBaseIntelligentPointer 0x00A01C10
//   (PObservedThing), _List_base<CIntelligentPointer<CThing> >::clear 0x004B8050 (AvailableCamPoints), free 0x00BFEA14,
//   operator delete 0x00BFE9BC (CCPPointerInfo blocks), the CCPPointerInfo::DeleteFunc pointer (__fastcall), virtual
//   CDefPointeeBase slot 1 (Destroy) and the CIntelligentPointer virtual destructor (ScanThings elements).
// Global: the default camera-mode def pointer 0x013BA8D8 (the CDefPointer<const CCameraModeDef> the landed PushLookAround
//   0x00699A50 / 0x0069E3D0 pass to the mode constructors).
// Label: catalog "CGameCameraManager_Destructor" -- CGameCameraManager::~CGameCameraManager (non-deleting).
// Layout: retail is 0x24 bytes narrower than Ego_r.pdb (0x160 vs 0x184; retail CTools 0x20, STLport vector 12, list 4, map 12) -- as the
//   landed CGameCameraManager rows (PDef +0x134, UsingCameraManually +0x12c, PObservedThing +0x100); PDB member names.
// Shape: the body stores the three iterators and resets the default def, as in FableWin.exe (0x021FCEB0: Reset(0)); the rest is the
//   compiler's member-wise destruction. The count of a def pointer is dropped through the pointee's own inline Release.
// Class (account C, 2026-12-26): engine/CGameCameraManager.h and engine/CAIGameCameraBase.h, so both class tables have all slots of Fable.exe.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CAIGAMECAMERABASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CCAMERAMODEDEF_CYLINDER
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#define FABLE_RETAIL_CDEFPOINTER_RESET
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_POINTEE
#define FABLE_RETAIL_NCAMERAMODES_CTOOLS_SCAN_THINGS_PASS30
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CCAMERA_CTORS
#define FABLE_RETAIL_NCAMERAMODES_CTOOLS_CTOR
#define FABLE_RETAIL_CGAMECAMERAMANAGER_FULL
#define FABLE_RETAIL_NCAMERAMODES_CBASE_MEMBERS
#define FABLE_RETAIL_NCAMERAMODES_CBASE_STRING_CAGE
#define FABLE_RETAIL_NCAMERAMODES_CBASE_TYPED_COMPOSITES
#define FABLE_RETAIL_NCAMERAMODES_CSTRINGANDCAGE_INIT
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CGAMECAMERAMANAGER_REMOVECOMBATCAMERAMODE
#define FABLE_RETAIL_CGAMECAMERAMANAGER_SETCAMERAMANAGERDEF_MODES
#define FABLE_RETAIL_CGAMECAMERAMANAGER_SETUPMAINCAMERAMANAGERSETDEF
#include "engine/CIntelligentPointer.h"
#include "fable_string.h"
#include "engine/CGameCameraManager.h"
#include "engine/NCameraModes_CBase.h"
#include "engine/NCameraModes_CBaseInit.h"
#include "engine/NCameraModes_CStringAndCage.h"
#include "engine/CCameraManagerSetDef.h"
#include "engine/CThing.h"
#include "engine/CCameraModeDef.h"
namespace { extern CDefPointer<const CCameraModeDef> DEFAULT_CAMERA_MODE_DEF; }   // 0x013BA8D8

CGameCameraManager::~CGameCameraManager()
{
    CameraListIndex = 0;
    InitialModeCameraListIndex = 0;
    SpecialCameraListIndex = 0;
    DEFAULT_CAMERA_MODE_DEF.Reset(0);
}
