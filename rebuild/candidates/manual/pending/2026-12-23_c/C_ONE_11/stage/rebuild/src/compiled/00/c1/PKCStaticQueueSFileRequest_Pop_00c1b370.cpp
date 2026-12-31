// PKCStaticQueue<SFileRequest>::Pop(SFileRequest* item) -- take the oldest record: trace "Nothing in this queue - you should have checked first!" (PKCStaticQueue.h line 67) and break when the queue is empty, then copy the record at the tail index into item, drop the count and return item
// Leaf: ?Pop@?$PKCStaticQueue@USFileRequest@@@@UAE?AUSFileRequest@@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C1B370, 225 bytes, thiscall `ret 4`, EH-framed (the trace string, state 0).
// Identity (descriptive; libpk has no PDB or RTTI): slot 0 of PKCStaticQueue<SFileRequest>'s vtable 0x012B2FC8 (slot 1
//   Push 0x00C1AEC0), the class the landed constructor 0x00C1B340 names from this very trace
//   ("d:\dev\audio\ver_fable_1.5_b\libpk\PKCStaticQueue.h"). The catalog's gapscan name is a placeholder.
// Callees: OldestIndex 0x00C1B460, the trace string's `__fastcall` appenders 0x00C0DEC0 / 0x00C0DF00, its destructor 0x00C0BA40, the debugger break temporary 0x00C16750.
// The body is Pop of libpk/PKCStaticQueue.h: the 28-byte record goes through the hidden result pointer, which is the argument of the older model.
#define FABLE_RETAIL_PKCSTATICQUEUE_PUSH_POP
#define FABLE_RETAIL_BANK_LOAD_WRAPPER_PASS23
#define FABLE_RETAIL_PKCDEFAULTFILEMANAGER_VIRTUALS
#define FABLE_RETAIL_PKCDEFAULTFILEMANAGER_MEMBERS
#include "libpk/PKCStaticQueue.h"
#include "libpk/PKCDefaultFileManager.h"

template SFileRequest PKCStaticQueue<SFileRequest>::Pop();
