// CPersistContext_TransferableVectorOfSubComponents<CFireHeartPatternDef>::Size() -- the element count `TransVector->size()` (signed (last - first) / sizeof(T))
// Leaf: ?Size@?$CPersistContext_TransferableVectorOfSubComponents@VCFireHeartPatternDef@@@@EAEJXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00F33D00, a slot of the no-RTTI vtable at 0x01301C40
// (slots: Size, Resize, AreDefaultValsApplied, SetDefaultValsApplied, Transfer -- the PDB method set of
// CPersistContext_TransferableVectorOfSubComponents<T>, mangled `?Size@?$CPersistContext_TransferableVectorOfSubComponents@VCFireHeartPatternDef@@@@...`).
// The wrapper is the one the "FHPatterns" vector (Transfer 0x00F33B90 builds this wrapper for its text-load arm).
// Element: CFireHeartPatternDef, 0x34 bytes in retail (Ego_r.pdb says 60: its STLport vector members are 12 bytes in
// retail, 16 in the PDB). The manifest label `CPersistContext_TransferableVector::vfunc_N` is propagated.
// Layout: engine/CDefClassBase.h (Ego_r.pdb): three one-bit members Setup, Template, DefaultValsApplied at +0x24; DefaultValsApplied is bit 2
//   (the retail `shr al,2` / `and dl,4`).
// Shape: `mov eax,[ecx+4] ; mov ecx,[eax+4] ; sub ecx,[eax]` then the magic-number signed division by sizeof(T).
#define FABLE_RETAIL_CPERSISTCONTEXT_TRANSFERABLEVECTOROFSUBCOMPONENTSGENERICTYPE_NOVTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include "engine/CFireHeartPatternDef.h"
#include "engine/CPersistContext_TransferableVectorOfSubComponents.h"

// 0x00F342B0 has a file of its own.
template <> void CPersistContext_TransferableVectorOfSubComponents<CFireHeartPatternDef>::Resize(long size);

namespace {
// Fidelity: scaffolding, not retail. Never called: makes this object write the wrapper's class table 0x01301C40 and with it the four functions as pick-any copies.
void* ReferenceConstructor(std::vector<CFireHeartPatternDef>& value) { return new CPersistContext_TransferableVectorOfSubComponents<CFireHeartPatternDef>(value); }
}
