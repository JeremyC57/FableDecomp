// CChestDef::CChestDef() -- the implicit default constructor: CSubDefClassBase() 0x0044C0C0, the class table 0x0123ACDC, then CCharString() for OpenAnimationForCreature (+0x30)
// Leaf: ??0CChestDef@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004D3826, 26 bytes.
// Name: Ego_r.pdb 0x004F1866, FableWin.pdb 0x01BA29BF.
// Class: engine/CChestDef.h with the members of Ego_r.pdb and the virtual functions of the PDB class record, so the table this unit writes has all 25 slots of Fable.exe.
// The constructor is the compiler's own; a function of this file, never called, makes the compiler write it here.
// Shape: the definition modules are compiled for size; the pragma stands behind the includes, so that inline functions of the headers keep the command line's setting.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHESTDEF_VIRTUAL_MODEL
#define FABLE_RETAIL_CCHESTDEF_MEMBER_TYPES
#include "fable_string.h"
#include "engine/CChestDef.h"
#pragma optimize("s", on)

namespace {
// Fidelity: scaffolding, not retail. Never called.
void* ReferenceConstructor() { return new CChestDef; }
}
