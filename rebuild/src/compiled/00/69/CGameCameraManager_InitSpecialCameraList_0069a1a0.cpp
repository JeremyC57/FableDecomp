// CGameCameraManager::InitSpecialCameraList() -- rebuild the special camera list: clear it, look up every speciality camera mode def the manager def names and append each one found, then point the special list index at its start
// Leaf: ?InitSpecialCameraList@CGameCameraManager@@AAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0069A1A0, 228 bytes (+ int3 padding to 256), thiscall, plain `ret`.
// Identity: the catalog's "CGameCameraManager_PopulateListFromData" is a descriptive auto label. FableWin.pdb lists the
//   private ?InitSpecialCameraList@CGameCameraManager@@AAEXXZ next to InitManualCameraList; the body reads
//   CCameraManagerDef::SpecialityCameraList (PDef +0x134, the def's vector<long> at +0x48) into SpecialCameraList
//   (+0x11C) and sets SpecialCameraListIndex (+0x128). Single caller 0x0069A894.
// Callees: std::__copy(first, last, result, const random_access_iterator_tag&, int*) 0x0069CB80 and
//   std::__destroy_aux(first, last, const __false_type&) 0x0069D2B0 (landed; clear() = erase(begin(), end())),
//   CGameDefinitionManager::GetDef<CCameraModeDef>(long, CDefPointer&) 0x0056D0C0 (landed),
//   vector::_M_insert_overflow 0x0069DBB0 (push_back's regrowth), the def's virtual Destroy (slot 1).
// Layout: CGameCameraManager in its retail layout -- engine/CGameCameraManager.h carries the Ego_r.pdb debug-STL offsets
//   (SpecialCameraList +0x130 there), retail has 4-byte lists, 12-byte vectors and no InitialModeCameraListIndex:
//   World +0x74, SpecialCameraList +0x11C, SpecialCameraListIndex +0x128, PDef +0x134. CWorld::DefinitionManager +0x10.
// Shape: the definition manager is a local read before the loop; per id the global index read into a local first (else
//   the id takes ecx and the GetDef `this` load sinks below both pushes), a fresh CDefPointer (zeroed after the argument
//   pushes), GetDef, push_back (null-tested placement copy with AddRef, else _M_insert_overflow(finish, x, tag, 1, true)),
//   and the pointer's destructor (null test, `dec [p+4] ; jne`, virtual slot 1). Both STLport tags share one frame word.
//   GetDef and _M_insert_overflow are same-TU noinline stand-ins: with bare declarations VC7.1 assumes both may rewrite
//   the def local and re-reads it from the frame after each call (254 bytes); retail keeps it in ebp.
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
#include "engine/CWorld.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CGameCameraManager.h"
#include "engine/CCameraManagerDef.h"
#include "engine/NCameraModes_CScriptModuleBase.h"
#include "engine/CCameraModeDef.h"

void CGameCameraManager::InitSpecialCameraList()
{
    SpecialCameraList.clear();
    const CGameDefinitionManager& definitions = World.PeekDefinitionManager();
    for (std::vector<long>::const_iterator it = PDef->SpecialityCameraList.begin(); it != PDef->SpecialityCameraList.end(); ++it) {
        long globalIndex = *it;
        CDefPointer<const CCameraModeDef> def;
        if (definitions.GetDef(globalIndex, &def))
            SpecialCameraList.push_back(def);
    }
    SpecialCameraListIndex = SpecialCameraList.begin();
}
