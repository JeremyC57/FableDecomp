// CPrizeScoreDef::CPrizeScoreDef() -- the definition's default constructor: CResource, the def base defaults, the vtable
// Leaf: ??0CPrizeScoreDef@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x007D10C0, 29 bytes, thiscall, plain `ret`.
// Identity (proven): stores vtable 0x012437D4 (RTTI .?AVCPrizeScoreDef@@); Ego_r.pdb CPrizeScoreDef: Score (float) and Mult (long), left for the loader.
// Callees: CResource::CResource() 0x009FBEC0.
// Shape (family M030, representative 0x0044C0C0): the inline `__declspec(novtable)` CDefClassBase constructor (flag bits
//   cleared in place, PDefManager zeroed; pack(1)), then this class's vtable store.
// Header debt: engine/CDefClassBase.h is a flat layout without the base chain / constructor.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CSUBDEFCLASSBASE_COPY_FORCEINLINE
#define FABLE_RETAIL_DEF_CLASS_BASE_CTORS
#define FABLE_RETAIL_CDEFCLASSBASE_CTOR_SUBDEF_FRIEND
#define FABLE_RETAIL_CSUBDEFCLASSBASE_CTOR_INLINE
#include "fable_compiler.h"
#include "engine/CPrizeScoreDef.h"

#pragma optimize("s", on)
namespace {
// Fidelity: scaffolding, not retail. Never called. VC7.1 writes the deleting destructor with the setting of the first function that uses the class table;
// the one of Fable.exe is written for size.
CPrizeScoreDef* FirstUse(const CPrizeScoreDef& other) { return new CPrizeScoreDef(other); }
}
#pragma optimize("", on)

namespace {
// Inline-budget: scaffolding, not retail: makes this object emit the function above as the pick-any copy its callers have. Internal to this TU; never called.
void* ReferenceConstructor() { return new CPrizeScoreDef(); }
}
