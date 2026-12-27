// EH unwind funclet @ 0x012118F3 of CStreamRequestWorker::~CStreamRequestWorker (parent @ 0x00C14560): VC7.1 emits the
// unwind funclets and the __ehhandler thunk of an EH-framed function as one block after the function;
// the linker placed Fable's blocks at 0x0121xxxx. This funclet is 11 bytes at +0x13 of the parent's
// block and is produced by the parent's translation unit, included below (no code of its own).
// Parent evidence: retail FuncInfo 0x0136AAD0 lists 0x012118F3 in its unwind map; its __ehhandler thunk
// 0x01211906 (mov eax, FuncInfo) is pushed by the parent's EH prologue at 0x00C14560.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x012118F3, oracle length 11 bytes.
// Grade: landed -- byte-exact (the parent's object, funclet block offset 0x13) and the parent's
//        behaviour test PASS under the Linux lane (Wine + cl 13.10.3077).
// Flags: /O2 /Oy /W3 /EHsc
#include "../src/compiled/00/c1/PKCWorkerQueue00c14560_PKCWorkerQueue00c14560_00c14560.cpp"