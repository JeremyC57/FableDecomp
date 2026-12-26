// EH unwind funclet @ 0x012133A0 of CStreamRequestWorker::Push (parent @ 0x00C27130): VC7.1 emits the
// unwind funclets and the __ehhandler thunk of an EH-framed function as one block after the function;
// the linker placed Fable's blocks at 0x0121xxxx. This funclet is 8 bytes at +0x0 of the parent's
// block and is produced by the parent's translation unit, included below (no code of its own).
// Parent evidence: retail FuncInfo 0x0136CC90 lists 0x012133A0 in its unwind map; its __ehhandler thunk
// 0x012133A8 (mov eax, FuncInfo) is pushed by the parent's EH prologue at 0x00C27130.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x012133A0, oracle length 8 bytes.
// Grade: landed -- byte-exact (the parent's object, funclet block offset 0x0) and the parent's
//        behaviour test PASS under the Linux lane (Wine + cl 13.10.3077).
// Flags: /O2 /Oy /W3 /EHsc
#include "../src/compiled/00/c2/CMailboxQueue00c27130_PostMessage_00c27130.cpp"