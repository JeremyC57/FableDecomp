// CCameraManagerDef::CCameraManagerDef() -- the def constructor: the out-of-line CParentDefClassBase() 0x00430370, the CCameraManagerDef vtable, then the members' constructors
// Leaf: ??0CCameraManagerDef@@QAE@XZ
// Retail: Fable.exe @ 0x00456795. Identity: the vtable it stores, 0x01233BE4, is RTTI .?AVCCameraManagerDef@@ : CParentDefClassBase
//   (ghidra_out/rtti_bases.tsv); Ego_r.pdb / FableWin.pdb ??0CCameraManagerDef@@QAE@XZ.
// Callees: CParentDefClassBase::CParentDefClassBase 0x00430370 (Ego_r.pdb / FableWin.pdb ??0CParentDefClassBase@@QAE@XZ), the shared
//   engine/CParentDefClassBase.h retail model.
// Layout: Ego_r.pdb CCameraManagerDef members, at the retail offsets (the retail CParentDefClassBase is 0x39 bytes and STLport containers
//   are smaller than the Ego_r Dinkumware ones). No engine header models CCameraManagerDef, so it is declared here.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#include "engine/CParentDefClassBase.h"
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CDefString.h"
#define FABLE_RETAIL_CGAMECAMERAMANAGER_HEIGHTLIMITS_PASS24
#define FABLE_RETAIL_CCAMERAMANAGERDEF_DEF_OVERRIDES
#include "engine/CCameraManagerDef.h"

CCameraManagerDef::CCameraManagerDef()
{
}
#pragma optimize("s",on)   // the implicit destructor this unit emits with the vtable (0x004567DB) is the size form, as its own row
