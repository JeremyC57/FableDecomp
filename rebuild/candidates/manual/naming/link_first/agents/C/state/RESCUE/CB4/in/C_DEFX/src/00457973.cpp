// CSpecialAbilitiesHealLifeDef::CSpecialAbilitiesHealLifeDef() -- the definition's default constructor: CParentDefClassBase, the vtable, then the empty member vectors
// Leaf: ??0CSpecialAbilitiesHealLifeDef@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00457973, 47 bytes, thiscall, plain `ret` (size-optimised module).
// Identity (proven): stores vtable 0x0123446C (RTTI .?AVCSpecialAbilitiesHealLifeDef@@); the zeroed vectors at +0x3c, +0x48, +0x54 are Ego_r.pdb
//   CSpecialAbilitiesHealLifeDef's vector members HealthIncreasePerFrame, TotalHealthIncrease, RadiusOfEffect (12-byte retail vectors after the 0x39-byte CParentDefClassBase part).
// Callees: CParentDefClassBase::CParentDefClassBase() 0x00430370.
// Shape (family M041, representative 0x00457973): `optimize("s", on)` -- the base constructor out of line, the vtable
//   store, then each STLport vector's inline default constructor (three zero stores).
//   (Ego_r.pdb: none).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CTCHEALLIFE_START_ORIGINAL
#define FABLE_RETAIL_CSPECIALABILITIESHEALLIFEDEF_COPY_DECLS
#define FABLE_RETAIL_CSPECIALABILITIESHEALLIFEDEF_DEF_OVERRIDES
#define FABLE_RETAIL_CSPECIALABILITIESHEALLIFEDEF_DTOR_DECL
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CSpecialAbilitiesHealLifeDef.h"
#pragma optimize("s", on)

CSpecialAbilitiesHealLifeDef::CSpecialAbilitiesHealLifeDef()
{
}
