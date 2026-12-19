// CCameraManagerDef::CCameraManagerDef() -- the def constructor: the out-of-line CParentDefClassBase() 0x00430370, the CCameraManagerDef vtable, then the members' constructors
// Leaf: ??0CCameraManagerDef@@QAE@XZ
// Retail: Fable.exe @ 0x00456795. Identity: the vtable it stores, 0x01233BE4, is RTTI .?AVCCameraManagerDef@@ : CParentDefClassBase
//   (ghidra_out/rtti_bases.tsv); Ego_r.pdb / FableWin.pdb ??0CCameraManagerDef@@QAE@XZ.
// Callees: CParentDefClassBase::CParentDefClassBase 0x00430370 (Ego_r.pdb / FableWin.pdb ??0CParentDefClassBase@@QAE@XZ), the shared
//   engine/CParentDefClassBase.h retail model.
// Layout: Ego_r.pdb CCameraManagerDef members, at the retail offsets (the retail CParentDefClassBase is 0x39 bytes and STLport containers
//   are smaller than the Ego_r Dinkumware ones).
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

// CX1 (2026-12-19): the class is the shared engine/CCameraManagerDef.h (DEF_OVERRIDES declares this constructor and the three overrides),
//   and the unit is size-optimised, as its destructor 0x004567DB (same unit, emitted here with the vtable): with the speed form the
//   implicit destructor copy this object emits differs from that row's; the constructor bytes are the same either way.
#pragma optimize("s",on)
CCameraManagerDef::CCameraManagerDef()
{
}
