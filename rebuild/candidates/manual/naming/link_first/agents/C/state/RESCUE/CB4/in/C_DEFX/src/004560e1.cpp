// CHeroStatsDef::CHeroStatsDef() -- definition default constructor: the CParentDefClassBase base, this vtable, and the ten vector members emptied (scalars left to the loader)
// Leaf: ??0CHeroStatsDef
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004560E1, length 155 bytes.
// Callees: CParentDefClassBase::CParentDefClassBase @ 0x00430370. Vtable 0x012339DC.
// Layout: Ego_r.pdb CHeroStatsDef with retail sizes -- the base is 0x3c bytes (PDB 0x40) and each retail vector
// is 12 bytes (PDB 16), so AppearanceModifierScaling sits at +0x70, RenownLevelCosts +0xac, RenownLevelMaxFollowers
// +0xb8, RenownLevelMaxBoastingCrowd +0xc4, TradeSkillForGuileLevel +0xf0, StatLevels +0xfc,
// MaxHitPointsPerHealthLevel +0x108, MaxStaminaPointsPerMagicPowerLevel +0x114,
// SoundDistanceMultiplierPerStealthLevel +0x120, VisibilityMultiplierPerStealthLevel +0x12c.
// Shape: the vtable store precedes the zero stores, so every zeroed triple is a member object with an inline
// constructor; a size TU (`#pragma optimize("s", on)`: each vector past +0x80 is addressed once with
// `lea ecx` instead of three disp32 stores). The STLport _Vector_base + _STLP_alloc_proxy model (as the landed CTCMultiArrow 0x007CC7D0)
// is the retail vector shape; one zero register; the first vector (+0x70, disp8) addressed off esi.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CHEROSTATSDEF_VECTORS
#define FABLE_RETAIL_CHEROSTATSDEF_DEF_OVERRIDES
#define FABLE_RETAIL_CHEROSTATSDEF_DTOR_DECL
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CAppearanceModifierScalingDef.h"
#include "engine/CHeroStatsDef.h"
#pragma optimize("s", on)

CHeroStatsDef::CHeroStatsDef()
{
}
