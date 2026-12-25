// CSpecialAbilitiesDivineWrathDef::CSpecialAbilitiesDivineWrathDef() -- def base, own vtable, fifteen empty vectors (six CDefString sound lists, eight float tables, the stamina/damage tables); the scalars are left unset
// Retail: Fable.exe (TLC, VC7.1) @ 0x00458033, 188 bytes. Vtable 0x0123487C. Callee: CParentDefClassBase::CParentDefClassBase @ 0x00430370.
// Layout: Ego_r.pdb CSpecialAbilitiesDivineWrathDef minus 4 (0x3C-byte retail def base) with 12-byte retail vectors (the dtor 0x00458111 frees the same offsets).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CSPECIALABILITIESDIVINEWRATHDEF_DEF_OVERRIDES
#define FABLE_RETAIL_CSPECIALABILITIESDIVINEWRATHDEF_DTOR_DECL
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CSpecialAbilitiesDivineWrathDef.h"
#pragma optimize("s", on)

CSpecialAbilitiesDivineWrathDef::CSpecialAbilitiesDivineWrathDef()
{
}
