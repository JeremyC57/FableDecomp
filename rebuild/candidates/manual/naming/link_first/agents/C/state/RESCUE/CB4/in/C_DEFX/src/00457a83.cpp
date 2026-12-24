// CSpecialAbilitiesTurncoatSpellDef::CSpecialAbilitiesTurncoatSpellDef() -- base CParentDefClassBase() (0x00430370), this class's vtable, then the five retail float vectors +0x3c..+0x74 built empty
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00457A83, length 65 bytes.
// Leaf: ??0CSpecialAbilitiesTurncoatSpellDef
// The chunk label (CSoundDef::CSoundDef) is propagated from the byte-identical CSoundDef constructor
// 0x00458413: the vtable stored here, 0x0123453C, is CSpecialAbilitiesTurncoatSpellDef (rtti-vtables.tsv;
// its slot 20, GetSizeofClass, is 0x00457AC4, right behind this body).
// Callees: 0x00430370 (the shared def root constructor). Layout from the PDB (Ego_r: five vector<float>
// from +0x40, 144 bytes) shifted to the retail build (def root ends at +0x3c, 12-byte retail vectors).
// Shape: `xor eax,eax` before the vtable store, the vtable store before fifteen `mov [esi+N],eax`: each
// vector is a member object with an inline constructor.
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
#define FABLE_RETAIL_CSPECIALABILITIESTURNCOATSPELLDEF_TRANSFER
#define FABLE_RETAIL_CSPECIALABILITIESTURNCOATSPELLDEF_CTOR_DECL
#define FABLE_RETAIL_CSPECIALABILITIESTURNCOATSPELLDEF_COPY_DECLS
#define FABLE_RETAIL_CSPECIALABILITIESTURNCOATSPELLDEF_DTOR_DECL
#define FABLE_RETAIL_CSPECIALABILITIESTURNCOATSPELLDEF_RTTI_DECLS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CSpecialAbilitiesTurncoatSpellDef.h"
#pragma optimize("s", on)

CSpecialAbilitiesTurncoatSpellDef::CSpecialAbilitiesTurncoatSpellDef()
{
}
