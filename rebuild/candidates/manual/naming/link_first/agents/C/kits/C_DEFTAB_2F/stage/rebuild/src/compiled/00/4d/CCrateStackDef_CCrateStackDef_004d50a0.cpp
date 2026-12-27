// CCrateStackDef::CCrateStackDef() -- the implicit constructor: the constructor of the base class, the members' own constructors and the class table 0x0123C86C
// Leaf: ??0CCrateStackDef@@QAE@XZ
// Name: FableWin.pdb 0x01BB1394 (one PDB).
// TU: the unit of Alloc 0x004D8A6A is compiled for size, which aligns a function to one byte. This constructor stands on a 16-byte boundary in Fable.exe, so the row writes it itself, for speed (same bytes), from the class and switches of that unit.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCRATESTACKDEF_ALLOC
#define FABLE_RETAIL_CCRATESTACKDEF_VIRTUAL_MODEL
#define FABLE_RETAIL_WAREHOUSE_MOVE_CRATES_PASS29
#include "fable_string.h"
#include "engine/CCrateStackDef.h"

namespace {   // Fidelity: scaffolding, not retail
#pragma optimize("s", on)
// The class table is named here first, so the deleting destructor beside it is compiled for size as its home 0x004D8A8E. Never called, no code.
inline void* CopyOne(const CCrateStackDef& def) { return new CCrateStackDef(def); }
#pragma optimize("", on)
// Never called: makes this object write the implicit constructor out of line.
#pragma inline_depth(0)
void* BuildOne() { return new CCrateStackDef; }
#pragma inline_depth()
}
