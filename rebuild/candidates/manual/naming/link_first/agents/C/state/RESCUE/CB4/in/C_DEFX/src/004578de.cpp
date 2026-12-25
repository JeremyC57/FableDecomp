// CSpecialAbilitiesDrainLifeDef::CSpecialAbilitiesDrainLifeDef() -- base CParentDefClassBase() (0x00430370), this class's vtable, then the four retail vectors +0x3c..+0x68 built empty
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004578DE, length 56 bytes.
// Leaf: ??0CSpecialAbilitiesDrainLifeDef
// The chunk label (CSpecialAbilitiesBattleChargeDef) is propagated: the vtable stored here, 0x01234404, is
// CSpecialAbilitiesDrainLifeDef (rtti-vtables.tsv; its slot 20, GetSizeofClass, is 0x00457916, right
// behind this body). Callees: 0x00430370 (the shared def root constructor). Layout from the PDB (Ego_r:
// four vectors from +0x40 and SpellDelaySecs; 132 bytes) shifted to the retail build (def root ends at
// +0x3c, 12-byte retail vectors): vectors +0x3c/+0x48/+0x54/+0x60, SpellDelaySecs +0x6c.
// Shape: `xor eax,eax` before the vtable store, the vtable store before twelve `mov [esi+N],eax`: each
// vector is a member object with an inline constructor; the float is left uninitialised.
// Layout: CParentDefClassBase is the retail def chain from the shared headers (FABLE_RETAIL_DEF_CLASS_BASE opt-in:
//   vtable 0x01230CBC, 0x39 bytes packed; ctor 0x00430370, ~CParentDefClassBase 0x00430300, copy 0x0046EE98,
//   operator= 0x00431ED0).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CDRAINLIFEDEF_PASS22
#define FABLE_RETAIL_CSPECIALABILITIESDRAINLIFEDEF_TRANSFER
#define FABLE_RETAIL_CSPECIALABILITIESDRAINLIFEDEF_DEF_OVERRIDES
#define FABLE_RETAIL_CSPECIALABILITIESDRAINLIFEDEF_DTOR_DECL
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CSpecialAbilitiesDrainLifeDef.h"
#pragma optimize("s", on)

CSpecialAbilitiesDrainLifeDef::CSpecialAbilitiesDrainLifeDef()
{
}
