// Leaf: ??0CPrizeScoreDef@@QAE@ABV0@@Z
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CSUBDEFCLASSBASE_COPY_FORCEINLINE
#include "fable_compiler.h"
#include "engine/CPrizeScoreDef.h"

namespace {
// Fidelity: scaffolding, not retail. Never called; it stands before the pragma, so that VC7.1 writes the copy constructor and the deleting destructor of the
// base with the setting of their homes.
void FirstUse(CSubDefClassBase* object, const CSubDefClassBase& other) { object->CSubDefClassBase::CSubDefClassBase(other); }
}
#pragma optimize("s", on)

// CPrizeScoreDef::CPrizeScoreDef(const CPrizeScoreDef&) -- copy constructor: CDefClassBase copy, this vtable,
// then Score and Mult copied.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004EDC9B, length 39 bytes.
// Callees: CDefClassBase::CDefClassBase(const CDefClassBase&) @ 0x0046644C. Vtable 0x012437D4 = CPrizeScoreDef
// (rtti-vtables.tsv); the manifest label "CCardDef::CCardDef" is propagated and rejected.
// PDB CPrizeScoreDef (sizeof 0x30): CDefClassBase occupies 0x25 bytes (padded to 0x28), +0x28 float Score,
// +0x2C long Mult. Score is copied with a plain dword move, so it is modelled as a dword here.

namespace {
// Inline-budget: scaffolding, not retail: makes this object emit the function above as the pick-any copy its callers have. Internal to this TU; never called.
void* ReferenceConstructor(class CPrizeScoreDef const & a0) { return new CPrizeScoreDef(a0); }
}
