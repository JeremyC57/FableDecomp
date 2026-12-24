// CSpecialAbilitiesPhysicalShieldDef::CSpecialAbilitiesPhysicalShieldDef() -- default ctor: def base, own vtable, the five sound CDefStrings (two of them arrays) unset, and eight empty float vectors
// Leaf: ??0CSpecialAbilitiesPhysicalShieldDef@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00457776, 179 bytes.
// Name: Ego_r.pdb 0x004613AA, FableWin.pdb 0x01943D64. It stores the class table 0x0123439C (RTTI name CSpecialAbilitiesPhysicalShieldDef).
// Class: engine/CSpecialAbilitiesPhysicalShieldDef.h with the members and the virtual functions of the PDB class record, so the table this unit writes has all 25 slots of Fable.exe.
// Shape: the definition modules are compiled for size; the pragma stands behind the includes, so that inline functions of the headers keep the command line's setting.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_PHYSICAL_SHIELD_EFFECT_PASS26
#define FABLE_RETAIL_CSPECIALABILITIESPHYSICALSHIELDDEF_DEF_OVERRIDES
#define FABLE_RETAIL_CSPECIALABILITIESPHYSICALSHIELDDEF_DTOR_DECL
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CSpecialAbilitiesPhysicalShieldDef.h"
// Fidelity: scaffolding, not retail. VC7.1 writes the vector constructor iterator with the setting of the first function that uses it; this one, before the
// pragma, makes it the 48 bytes of the home 0x004038C0. Never called.
namespace {
struct CDefStringArray { CDefString Strings[2]; CDefStringArray(); };
CDefStringArray::CDefStringArray()
{
}
}
#pragma optimize("s", on)

CSpecialAbilitiesPhysicalShieldDef::CSpecialAbilitiesPhysicalShieldDef()
{
}
