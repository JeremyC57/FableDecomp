// EH unwind funclet @ 0x01212400 of PKCStaticQueue<SFileRequest>::Pop (parent @ 0x00C1B370): VC7.1 emits the
// unwind funclets and the __ehhandler thunk of an EH-framed function as one block after the function;
// the linker placed Fable's blocks at 0x0121xxxx. This funclet is 8 bytes at +0x0 of the parent's
// block and is produced by the parent's translation unit, included below (no code of its own). It destroys the local CString at ebp-10h (0x00C0BA40).
// Parent evidence: retail FuncInfo 0x0136BB10 lists 0x01212400 in its unwind map; its __ehhandler thunk
// 0x01212408 (mov eax, FuncInfo) is pushed by the parent's EH prologue at 0x00C1B370.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x01212400, oracle length 8 bytes.
// Grade: landed -- byte-exact (the parent's object, funclet block offset 0x0) and the parent's
//        behaviour test PASS under the Linux lane (Wine + cl 13.10.3077).
// Flags: /O2 /Oy /W3 /EHsc /Ob1
#include "../src/compiled/00/c1/PKCStaticQueueSFileRequest_Pop_00c1b370.cpp"