// CVillagerInteractionsDef::CVillagerInteractionsDef() -- the CParentDefClassBase base, this def's vtable, and its CDefString members unset (TablePos -1)
// Leaf: ??0CVillagerInteractionsDef@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00456F09, 26 bytes, thiscall, plain `ret`, returns this.
// Identity (proven): stores vtable 0x01233F24 (RTTI .?AVCVillagerInteractionsDef@@ : CParentDefClassBase : CDefClassBase : ...); FableWin.pdb / Ego_r.pdb
//   ??0CVillagerInteractionsDef@@QAE@XZ; the -1 stores sit on the class's CDefString members (Ego_r.pdb layout, retail = Ego_r.pdb - 4 (CParentDefClassBase holds an STLport vector)).
// Callees: CParentDefClassBase::CParentDefClassBase() 0x00430370.
// Shape (family K089, representative 0x0044C1DC): the implicit-style default constructor in a size TU: the base call, the
//   vtable store, each CDefString's inline `TablePos(-1)` as `or dword ptr [m],-1`; the POD members stay uninitialised.
// CDefString is defined above the size pragma: VC7.1 compiles an inline function's out-of-line COMDAT under the optimize setting in force
//   where it is defined, so the default constructor's copy is retail's 9-byte ??0CDefString (0x0042D9D0), not a size-form variant.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CVILLAGERINTERACTIONSDEF_DEF_OVERRIDES
#include "fable_string.h"
#include "engine/CVillagerInteractionsDef.h"
#pragma optimize("s", on)

CVillagerInteractionsDef::CVillagerInteractionsDef()
{
}
