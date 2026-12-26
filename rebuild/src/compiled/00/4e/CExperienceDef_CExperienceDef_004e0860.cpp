// CExperienceDef::CExperienceDef() -- the CSubDefClassBase base, this def's vtable, then its three class-type members' constructors
// Leaf: ??0CExperienceDef@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E0860, 42 bytes.
// Name: Ego_r.pdb 0x005020B7, FableWin.pdb 0x01BA974D. It stores the class table 0x01242104 (RTTI name CExperienceDef).
// Class: engine/CExperienceDef.h with the members and the virtual functions of the PDB class record, on the switches of Alloc 0x004E27AE, so the table this unit writes has all 25 slots of Fable.exe.
// Shape: the definition modules are compiled for size. The constructor stands on a 16-byte boundary in Fable.exe, so this row compiles it for speed (same bytes, alignment 16); the pragmas stand behind the includes.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_CTOR_NOINLINE
#define FABLE_RETAIL_STLP_TREE_CTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_CEXPERIENCEDEF_PASS22
#define FABLE_RETAIL_CEXPERIENCEDEF_ALLOC
#define FABLE_RETAIL_CEXPERIENCEDEF_DEF_OVERRIDES
#include "fable_string.h"
#include "engine/CExperienceDef.h"
namespace {   // Fidelity: scaffolding, not retail: the destructor is named here first, so it is compiled for speed; its home 0x004E27E0 stands on a 16-byte boundary too. Never called, no code.
inline void DestroyOne(CExperienceDef* def) { def->CExperienceDef::~CExperienceDef(); }
}
#pragma optimize("s", on)
namespace {   // Fidelity: scaffolding, not retail: the class table is named here first, so the deleting destructor beside it is compiled for size as its home 0x004E27C4. Never called, no code.
inline void* CopyOne(const CExperienceDef& def) { return new CExperienceDef(def); }
}
#pragma optimize("", on)

CExperienceDef::CExperienceDef()
{
}

#pragma optimize("s", on)   // the setting at the end of the unit counts for the template members and the destructor
