// CArmourDef::CArmourDef() -- the CParentDefClassBase base, this def's vtable, then its three class-type members' constructors
// Leaf: ??0CArmourDef@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00458573, 42 bytes, thiscall, plain `ret`, returns this.
// Identity (proven): stores vtable 0x01234AEC (RTTI .?AVCArmourDef@@ : CParentDefClassBase : CDefClassBase : ...); FableWin.pdb / Ego_r.pdb
//   ??0CArmourDef@@QAE@XZ; the constructed members are the Ego_r.pdb CArmourDef members at their retail offsets (retail = Ego_r.pdb - 4 .. - 0xC).
// Callees: CParentDefClassBase::CParentDefClassBase() 0x00430370, map<EObjectAugmentationType, float>() 0x00453536 (AugmentationResponse +0x3C), map<EDamageAttribute, float>() 0x00453554 (DamageTypeResponse +0x48, ArmourThresholds +0x54).
// Shape (family K090, representative 0x0044C3AA): the implicit-style default constructor: base call, vtable store, the
//   members' out-of-line default constructors in declaration order; the POD members stay uninitialised.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CARMOURDEF_COPY_DECLS
#define FABLE_RETAIL_CARMOURDEF_DEF_OVERRIDES
#define FABLE_RETAIL_CARMOURDEF_DTOR_DECL
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "engine/CArmourDef.h"
#pragma optimize("s", on)

CArmourDef::CArmourDef()
{
}
