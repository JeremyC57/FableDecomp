// CCountedPointer<CAnimationEntry>::Reset(CAnimationEntry*) (0x00696830) -- drop the shared count block (destroying the entry on the last reference), then adopt the new entry
// Leaf: ?Reset@?$CCountedPointer@VCAnimationEntry@@@@QAEXPAVCAnimationEntry@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00696830, 103 bytes.
// Identity: 0x00693C70 (CCreatureActionBase's constructor) calls it on PAnimEntry with a new CAnimationEntry. The delete function it stores in the block is
//   0x00696560, CCountedPointer<CAnimationEntry>::DeleteData.
// Callees: operator delete 0x00BFE9BC, operator new 0x00BFEA1A.
// Shape: the explicit instantiation of the member of engine/CCountedPointer.h; DeleteData is only declared here (its home is a row of its own).
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#include "engine/CAnimationEntry.h"
template void CCountedPointer<CAnimationEntry>::Reset(CAnimationEntry* data);
