// CSpecialAbilitiesPhysicalShieldDef::CSpecialAbilitiesPhysicalShieldDef() -- default ctor: def base, own vtable, the five sound CDefStrings (two of them arrays) unset, and eight empty float vectors
// Leaf: ??0CSpecialAbilitiesPhysicalShieldDef@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00457776, 179 bytes (reached by a `jmp` from 0x004600BE). Vtable 0x0123439C.
// Callees: CParentDefClassBase::CParentDefClassBase @ 0x00430370, `vector constructor iterator' @ 0x004038C0 (PowerUpSound
//   3 x 4 bytes, LoopingSound 4 x 4 bytes) with CDefString::CDefString @ 0x0042D9D0.
// Layout: Ego_r.pdb CSpecialAbilitiesPhysicalShieldDef (0x16c) minus 4 (0x3C-byte retail def base) with 12-byte retail
//   vectors, so engine/CSpecialAbilitiesPhysicalShieldDef.h (PDB offsets, 16-byte vectors) does not fit and the class is
//   modelled locally: InitSound +0x3c, PowerUpSound +0x40, CastSound +0x4c, LoopingSound +0x50, EndSound +0x60, the
//   float tables +0x64..+0xd3 (left unset), MaxWidth +0xd4, ColorStartLevel1..4 +0xec/+0xf8/+0x104/+0x110, ColorEnd
//   +0x11c, ColorHit +0x128, ManaDamage +0x138, ShieldCoversCarriedItems +0x144.
// Shape: size-optimised def module (`or [m],-1`, `lea ecx` vector zeroing through one shared zero register): the lone
//   CDefStrings use the inline `TablePos(-1)` ctor, the arrays go through the iterator with the out-of-line copy (held
//   in edi for both calls); an empty ctor body, as the landed CSpecialAbilitiesMultiStrikeDef ctor 0x00457178.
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
#define FABLE_RETAIL_PHYSICAL_SHIELD_EFFECT_PASS26
#define FABLE_RETAIL_CSPECIALABILITIESPHYSICALSHIELDDEF_DEF_OVERRIDES
#define FABLE_RETAIL_CSPECIALABILITIESPHYSICALSHIELDDEF_DTOR_DECL
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CSpecialAbilitiesPhysicalShieldDef.h"
#pragma optimize("s", on)

CSpecialAbilitiesPhysicalShieldDef::CSpecialAbilitiesPhysicalShieldDef()
{
}
