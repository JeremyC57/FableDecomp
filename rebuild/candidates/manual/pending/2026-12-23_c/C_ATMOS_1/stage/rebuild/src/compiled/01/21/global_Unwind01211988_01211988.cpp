// EH unwind funclet @ 0x01211988 of PKCDeferredBank::FreezeMaps (parent @ 0x00C14BC0): VC7.1 emits the
// unwind funclets and the __ehhandler thunk of an EH-framed function as one block after the function;
// the linker placed Fable's blocks at 0x0121xxxx. This funclet is 8 bytes at +0x0 of the parent's
// block and is produced by the parent's translation unit, included below (no code of its own).
// Parent evidence: retail FuncInfo 0x0136ABC0 lists 0x01211988 in its unwind map; its __ehhandler thunk
// 0x01211990 (mov eax, FuncInfo) is pushed by the parent's EH prologue at 0x00C14BC0.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x01211988, oracle length 8 bytes.
// Grade: landed -- byte-exact (the parent's object, funclet block offset 0x0) and the parent's
//        behaviour test PASS under the Linux lane (Wine + cl 13.10.3077).
// Flags: /O2 /Oy /W3 /EHsc
#include "../src/compiled/00/c1/PKCDeferredBank_SetOptionCD_00c14bc0.cpp"