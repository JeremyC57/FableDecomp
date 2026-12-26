// CHeroSuitDef::CHeroSuitDef() -- base CSubDefClassBase(), this vtable, then the embedded CMember_004df7ff member at +0x28
// Leaf: ??0CHeroSuitDef@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E0900, 26 bytes.
// Name: Ego_r.pdb 0x0050249D, FableWin.pdb 0x01BA9E67. It stores the class table 0x0124216C (RTTI name CHeroSuitDef).
// Class: engine/CHeroSuitDef.h with the members and the virtual functions of the PDB class record, on the switches of Alloc 0x004E2809, so the table this unit writes has all 25 slots of Fable.exe.
// Shape: the definition modules are compiled for size. The constructor stands on a 16-byte boundary in Fable.exe, so this row compiles it for speed (same bytes, alignment 16); the pragmas stand behind the includes.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_CTOR_NOINLINE
#define FABLE_RETAIL_STLP_TREE_CTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_CHEROSUITDEF_COPY
#define FABLE_RETAIL_CHEROSUITDEF_ALLOC
#define FABLE_RETAIL_CHEROSUITDEF_DEF_OVERRIDES
#include "fable_string.h"
#include "engine/CHeroSuitDef.h"
#pragma optimize("s", on)
namespace {   // Fidelity: scaffolding, not retail: the class table is named here first, so the deleting destructor beside it is compiled for size as its home 0x004E281F. Never called, no code.
inline void* CopyOne(const CHeroSuitDef& def) { return new CHeroSuitDef(def); }
}
#pragma optimize("", on)

CHeroSuitDef::CHeroSuitDef()
{
}

#pragma optimize("s", on)   // the setting at the end of the unit counts for the template members and the destructor
