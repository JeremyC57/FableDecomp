// CCountedPointer<CDebugManager>::DeleteData(void*) -- the deleter of the count block: operator delete 0x00BFE9BC (CDebugManager has no destructor to run)
// Leaf: ?DeleteData@?$CCountedPointer@VCDebugManager@@@@SIXPAX@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009A6B90, oracle length 8 bytes.
// Retail bytes:  push ecx ; call 0xbfe9bc ; pop ecx ; ret 
// Form: as row 0x00BA7990 (the same template function, other types), shared headers.
#include "engine/CDebugManager.h"
#include "engine/CCountedPointer.h"
template void FABLE_FASTCALL CCountedPointer<CDebugManager>::DeleteData(void*);
