// CSpecialAbilitiesMultiStrikeDef::CSpecialAbilitiesMultiStrikeDef() -- default ctor: def base, own vtable, the Sounds/Animations CDefString arrays (each -1 through the vector constructor iterator) and five empty vectors
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00457178, length 112 bytes (reached by a `jmp` from 0x0045F7BA).
// Callees: CParentDefClassBase::CParentDefClassBase @ 0x00430370, `vector constructor iterator' @ 0x004038C0 (x2, 4 x 4 bytes)
// with CDefString::CDefString @ 0x0042D9D0 (catalog "Field_SetToMinusOne"). Vtable 0x0123412C = CSpecialAbilitiesMultiStrikeDef.
// Layout: Ego_r.pdb CSpecialAbilitiesMultiStrikeDef (0xb4) minus 4 with 12-byte retail vectors: Sounds +0x3c, Animations +0x4c,
// HighlightWidth +0x5c (not initialised), HighlightColor +0x60, DelayTimeSecs +0x6c, NumHits +0x78, PerHitDamagerMultiplier +0x84,
// AttachmentPoint +0x90. TU `optimize("s", on)` (the def module), base as the landed COpinionPersonalityDef ctor 0x00456F71.
// Shape: an empty ctor body; the vector members' inline zeroing ctors share one zero register (VC addresses the later
// three through `lea eax`), the out-of-line CDefString ctor pushed once into edi for both iterator calls.
// Leaf: ??0CSpecialAbilitiesMultiStrikeDef
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CSPECIALABILITIESMULTISTRIKEDEF_COPY_DECLS
#define FABLE_RETAIL_CSPECIALABILITIESMULTISTRIKEDEF_DEF_OVERRIDES
#define FABLE_RETAIL_CSPECIALABILITIESMULTISTRIKEDEF_DTOR_DECL
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CSpecialAbilitiesMultiStrikeDef.h"
#pragma optimize("s", on)

CSpecialAbilitiesMultiStrikeDef::CSpecialAbilitiesMultiStrikeDef()
{
}
