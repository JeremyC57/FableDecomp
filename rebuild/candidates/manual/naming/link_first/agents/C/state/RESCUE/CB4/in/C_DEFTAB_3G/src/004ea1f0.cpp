// CAnimatingObjectDef::CAnimatingObjectDef() -- base CSubDefClassBase(), this vtable, then the embedded CMember_005dd2e0 member at +0x28
// Leaf: ??0CAnimatingObjectDef@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004EA1F0, 26 bytes.
// Name: Ego_r.pdb 0x00508C63, FableWin.pdb 0x01BADCC8. It stores the class table 0x0124376C (RTTI name CAnimatingObjectDef).
// Class: engine/CAnimatingObjectDef.h with the members and the virtual functions of the PDB class record, on the switches of Alloc 0x004EBA6E, so the table this unit writes has all 25 slots of Fable.exe.
// Shape: the definition modules are compiled for size. The constructor stands on a 16-byte boundary in Fable.exe, so this row compiles it for speed (same bytes, alignment 16); the pragmas stand behind the includes.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_CANIMATIONENTRY_DTOR_DECL
#define FABLE_RETAIL_CANIMATIONSET_CTOR_DECL
#define FABLE_RETAIL_CANIMATIONSET_TRANSFERBINARYIN
#define FABLE_RETAIL_CANIMATIONSET_ANIMS
#define FABLE_RETAIL_CANIMATINGOBJECTDEF_RTTI_DECLS
#define FABLE_RETAIL_CANIMATINGOBJECTDEF_ALLOC
#define FABLE_RETAIL_CANIMATINGOBJECTDEF_DEF_OVERRIDES
#include "fable_string.h"
#include "engine/CAnimationEntry.h"
#include "engine/CAnimatingObjectDef.h"
#pragma optimize("s", on)
namespace {   // Fidelity: scaffolding, not retail: the class table is named here first, so the deleting destructor beside it is compiled for size as its home 0x004EBA84. Never called, no code.
inline void* CopyOne(const CAnimatingObjectDef& def) { return new CAnimatingObjectDef(def); }
}
#pragma optimize("", on)

CAnimatingObjectDef::CAnimatingObjectDef()
{
}

#pragma optimize("s", on)   // the setting at the end of the unit counts for the template members and the destructor
