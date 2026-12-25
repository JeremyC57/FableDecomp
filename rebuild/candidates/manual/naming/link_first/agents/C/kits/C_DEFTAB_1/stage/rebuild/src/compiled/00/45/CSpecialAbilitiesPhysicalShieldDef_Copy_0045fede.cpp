// CSpecialAbilitiesPhysicalShieldDef::Copy(const CDefClassBase* other) -- copy every member of another CSpecialAbilitiesPhysicalShieldDef
// Leaf: ?Copy@CSpecialAbilitiesPhysicalShieldDef@@UAEXPBVCDefClassBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0045FEDE, 5 bytes: a tail call, `jmp` to CSpecialAbilitiesPhysicalShieldDef::operator= 0x0045FEE3 right behind it.
// Name: slot 19 of the class table 0x0123439C and both PDBs.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_PHYSICAL_SHIELD_EFFECT_PASS26
#define FABLE_RETAIL_CSPECIALABILITIESPHYSICALSHIELDDEF_DEF_OVERRIDES
#define FABLE_RETAIL_CSPECIALABILITIESPHYSICALSHIELDDEF_ASSIGN_DECL
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CSpecialAbilitiesPhysicalShieldDef.h"

void CSpecialAbilitiesPhysicalShieldDef::Copy(const CDefClassBase* other)
{
    *this = *(const CSpecialAbilitiesPhysicalShieldDef*)other;
}
