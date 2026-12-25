// CCreatureNavigationDef::CCreatureNavigationDef() -- the implicit constructor: the constructor of the base class, then the class table 0x0123E98C
// Leaf: ??0CCreatureNavigationDef@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004D7A60, 18 bytes.
// Name: FableWin.pdb 0x01B97007 (one PDB). Ego_r.pdb and FableWin.pdb mark the constructor as the compiler's own, so none is declared.
// Table: 0x0123E98C, written whole; the class is that of the shared header, with the switches of its Alloc 0x004DA871.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCREATURENAVIGATIONDEF
#define FABLE_RETAIL_CCREATURENAVIGATIONDEF_SUBDEF_BASE
#define FABLE_RETAIL_CCREATURENAVIGATIONDEF_ALLOC
#define FABLE_RETAIL_CCREATURENAVIGATIONDEF_DEF_VIRTUALS
#define FABLE_RETAIL_CCREATURENAVIGATIONDEF_RTTI_DECLS
#define FABLE_RETAIL_CSUBDEFCLASSBASE_COPY_FORCEINLINE   // with it the copy below brings the deleting destructor of the base in the form of its home 0x0044F620
#include "fable_string.h"
#include "engine/CCreatureNavigationDef.h"

namespace {   // Fidelity: scaffolding, not retail: the copy makes VC7.1 write the class table and with it the deleting destructor here, for size as in the home 0x004DA895. Never called.
#pragma optimize("s",on)
void* CopyOne(const CCreatureNavigationDef& def) { return new CCreatureNavigationDef(def); }
#pragma optimize("",on)
}
namespace {
// Inline-budget: scaffolding, not retail: makes this object emit the function above as the pick-any copy its callers have. Internal to this TU; never called.
#pragma inline_depth(0)
void* ReferenceConstructor() { return new CCreatureNavigationDef; }
#pragma inline_depth()
}
