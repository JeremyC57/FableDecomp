// CSpecialAbilitiesPhysicalShieldDef::GetSizeofClass() -- 0x148 bytes
// Leaf: ?GetSizeofClass@CSpecialAbilitiesPhysicalShieldDef@@UAEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00457829, 6 bytes: `mov eax,148h ; ret`.
// Name: slot 20 of the class table 0x0123439C and FableWin.pdb 0x01943EE0 (one PDB).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_PHYSICAL_SHIELD_EFFECT_PASS26
#define FABLE_RETAIL_CSPECIALABILITIESPHYSICALSHIELDDEF_DEF_OVERRIDES
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CSpecialAbilitiesPhysicalShieldDef.h"

unsigned long CSpecialAbilitiesPhysicalShieldDef::GetSizeofClass()
{
    return sizeof(CSpecialAbilitiesPhysicalShieldDef);
}
