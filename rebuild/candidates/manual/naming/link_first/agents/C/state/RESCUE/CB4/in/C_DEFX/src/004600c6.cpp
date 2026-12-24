// CSpecialAbilitiesDrainLifeDef::Copy(const CDefClassBase* other) -- copy every member of another CSpecialAbilitiesDrainLifeDef
// Leaf: ?Copy@CSpecialAbilitiesDrainLifeDef@@UAEXPBVCDefClassBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004600C6, 5 bytes: a tail call, `jmp` to CSpecialAbilitiesDrainLifeDef::operator= 0x004600CB right behind it.
// Name: slot 19 of the class table 0x01234404 and both PDBs.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CDRAINLIFEDEF_PASS22
#define FABLE_RETAIL_CSPECIALABILITIESDRAINLIFEDEF_DEF_OVERRIDES
#define FABLE_RETAIL_CSPECIALABILITIESDRAINLIFEDEF_ASSIGN_DECL
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CSpecialAbilitiesDrainLifeDef.h"

void CSpecialAbilitiesDrainLifeDef::Copy(const CDefClassBase* other)
{
    *this = *(const CSpecialAbilitiesDrainLifeDef*)other;
}
