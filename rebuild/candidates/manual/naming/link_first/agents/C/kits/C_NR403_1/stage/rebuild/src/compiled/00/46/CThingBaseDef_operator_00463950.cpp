// CThingBaseDef::operator=(const CThingBaseDef& other) -- memberwise def assignment: the parent def's out-of-line operator=, the component set (self-checked), the 21 one-bit flags and the eleven trailing dwords
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00463950, length 385 bytes (`ret 4`, returns `this` in eax).
// Callees: the parent def class's operator= @ 0x00431ED0, CSmallVector<CThingComponentSet::CEntry,8>::Copy @ 0x00463AE0 (reached only when the two
//   vectors differ: the small vector's inline operator= tests `&other != this`).
// Layout: Ego_r.pdb CThingBaseDef (0x74 bytes, Components +0x3D, flag bytes +0x45/+0x46/+0x47, GroupDef +0x48 ..
//   DefaultScriptData +0x70) less 4 in retail (the definition base is 0x39 bytes in retail): Components +0x39 (8 bytes,
//   unaligned: the def module is packed), flags +0x41/+0x42/+0x43, GroupDef +0x44 .. DefaultScriptData +0x6C.
//   CDefString is a single-dword handle copied as a plain dword. Class: engine/CThingBaseDef.h.
// Shape: the compiler-generated assignment: each `bool:1` field is a read-modify-write of its byte (`xor ; and mask ;
//   xor`), the last bit of a full byte via `and 7Fh`; the dwords alternate edx/eax/ecx.
// Leaf: ??4CThingBaseDef@@QAEAAV0@ABV0@@Z
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CSMALLVECTOR_SCHAR_SIZE
#define FABLE_RETAIL_ANIMATION_EVENTS_LOAD_PASS29
#define FABLE_RETAIL_CTHINGCOMPONENTSET_ENTRIES
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_CTHINGBASEDEF_COMPONENTS
#define FABLE_RETAIL_CTHINGBASEDEF_DEFAULTSCRIPT
#include "fable_string.h"
#include "engine/CThingBaseDef.h"

void AssignThingBaseDef(CThingBaseDef& to, const CThingBaseDef& from)
{
    to = from;
}
