// CCountedPointer<CDebugManager>::Reset(CDebugManager*) -- drop the shared count block (deleting the object with the last reference), then adopt the new object
// Leaf: ?Reset@?$CCountedPointer@VCDebugManager@@@@QAEXPAVCDebugManager@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009A6EE0, 103 bytes, `ret 4`.
// Identity: the count block that it builds holds the deleter 0x009A6B90, ?DeleteData@?$CCountedPointer@VCDebugManager@@@@SIXPAX@Z.
// Callees: the deleter through the block, operator delete 0x00BFE9BC, operator new 0x00BFEA1A (12-byte block: count, deleter, object).
// Shape: the default Reset of engine/CCountedPointer.h; the count is read again after the decrement, and the object is read back from the member.
#include "engine/CDebugManager.h"
#include "engine/CCountedPointer.h"
template void CCountedPointer<CDebugManager>::Reset(CDebugManager*);
