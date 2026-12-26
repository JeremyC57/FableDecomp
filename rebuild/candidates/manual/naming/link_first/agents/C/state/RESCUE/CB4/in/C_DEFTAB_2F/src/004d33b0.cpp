// CKickableDef::CKickableDef() -- the implicit constructor: the constructor of the base class, the members' own constructors and the class table 0x0123A7AC
// Leaf: ??0CKickableDef@@QAE@XZ
// Name: FableWin.pdb 0x01B9E189 (one PDB).
// TU: the unit of Alloc 0x004D7C2D is compiled for size, which aligns a function to one byte. This constructor stands on a 16-byte boundary in Fable.exe, so the row writes it itself, for speed (same bytes), from the class and switches of that unit.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CKICKABLEDEF
#define FABLE_RETAIL_CKICKABLEDEF_SUBDEF_BASE
#define FABLE_RETAIL_CKICKABLEDEF_ALLOC
#define FABLE_RETAIL_CKICKABLEDEF_DEF_VIRTUALS
#define FABLE_RETAIL_CKICKABLEDEF_RTTI_DECLS
#include "fable_string.h"
#include "engine/CKickableDef.h"

namespace {   // Fidelity: scaffolding, not retail
#pragma optimize("s", on)
// The class table is named here first, so the deleting destructor beside it is compiled for size as its home 0x004D7C51. Never called, no code.
inline void* CopyOne(const CKickableDef& def) { return new CKickableDef(def); }
#pragma optimize("", on)
// Never called: makes this object write the implicit constructor out of line.
#pragma inline_depth(0)
void* BuildOne() { return new CKickableDef; }
#pragma inline_depth()
}
