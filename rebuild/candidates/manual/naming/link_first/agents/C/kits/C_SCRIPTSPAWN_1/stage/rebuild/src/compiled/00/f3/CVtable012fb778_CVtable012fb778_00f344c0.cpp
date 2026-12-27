// CFeatDef::CFeatDef() -- the compiler's own default constructor of the feat definition: the base constructor, the class table, and the six CDefString members at -1
// Leaf: ??0CFeatDef@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00F344C0, length 39 bytes.
// Callees: CDefClassBase::CDefClassBase() 0x0042D9E0 (the constructor of CSubDefClassBase is expanded; its table store is dead).
// Identity: stores the class table 0x012FB778 of CFeatDef; ??0CFeatDef@@QAE@XZ in FableWin.pdb and Ego_d.pdb (Ego_r.pdb has no such symbol). The class records of all
//   three PDBs mark the constructor as made by the compiler, so it has no text here. In FableWin.pdb it stands in register_defs.obj directly behind its first user,
//   std::_Uninit_def_fill_n<CFeatDef>. Was ??0CVtable_012fb778 with a base called CPSCBase. Called at 0x00F34436 and 0x00F349BB.
// Shape: FeatName +0x28, Verb +0x2C, ItemReward +0x40, GF_FromRegion +0x54, GF_ToRegion +0x58 and CO_ItemName +0x60; the other members stay as they are.
// Pick-any: ??0CSubDefClassBase@@QAE@XZ (home 0x0044C0C0) is emitted here but not referenced; the copy is the one the landed 0x00F336F0 emits (PK_DEBT).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE_CTOR_DECL
#define FABLE_RETAIL_CSUBDEFCLASSBASE_CTOR_INLINE
#define FABLE_RETAIL_CFEATDEF_IMPLICIT_DTOR
#define FABLE_RETAIL_CFEATDEF_IMPLICIT_CTOR
#include "fable_string.h"
#include "engine/CFeatDef.h"

namespace {
// Two members of the class: VC7.1 calls the constructor for them instead of expanding it, so that this object has its copy. (`inline_depth(0)`, the form of the
//   row 0x00CD4450, does not work here: the constructor is made by the compiler and would call what Fable.exe expands.)
struct TwoFeats { CFeatDef First, Second; TwoFeats(); };
TwoFeats::TwoFeats() { }
void* ReferenceConstructor() { return new TwoFeats; }
}
