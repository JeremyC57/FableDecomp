// CSpecialAbilitiesMultiStrikeDef::CSpecialAbilitiesMultiStrikeDef() -- default ctor: def base, own vtable, the Sounds/Animations CDefString arrays (each -1 through the vector constructor iterator) and five empty vectors
// Leaf: ??0CSpecialAbilitiesMultiStrikeDef@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00457178, 112 bytes.
// Name: Ego_r.pdb 0x0045FC9F, FableWin.pdb 0x01940816. It stores the class table 0x0123412C (RTTI name CSpecialAbilitiesMultiStrikeDef).
// Class: engine/CSpecialAbilitiesMultiStrikeDef.h with the members and the virtual functions of the PDB class record, so the table this unit writes has all 25 slots of Fable.exe.
// Shape: the definition modules are compiled for size; the pragma stands behind the includes, so that inline functions of the headers keep the command line's setting.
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
// Fidelity: scaffolding, not retail. VC7.1 writes the vector constructor iterator with the setting of the first function that uses it; this one, before the
// pragma, makes it the 48 bytes of the home 0x004038C0. Never called.
namespace {
struct CDefStringArray { CDefString Strings[2]; CDefStringArray(); };
CDefStringArray::CDefStringArray()
{
}
}
#pragma optimize("s", on)

CSpecialAbilitiesMultiStrikeDef::CSpecialAbilitiesMultiStrikeDef()
{
}
