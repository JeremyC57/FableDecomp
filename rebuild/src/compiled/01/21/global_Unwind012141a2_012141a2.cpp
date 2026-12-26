// EH unwind funclet @ 0x012141A2 of CMemoryStream::CMemoryStream (parent @ 0x00C31F60): VC7.1 emits the
// unwind funclets and the __ehhandler thunk of an EH-framed function as one block after the function;
// the linker placed Fable's blocks at 0x0121xxxx. This funclet is 8 bytes at +0x0 of the parent's
// block and is produced by the parent's translation unit, included below (no code of its own). It destroys the IDataStream at +0x00 (0x00C31E80).
// Parent evidence: retail FuncInfo 0x0136DF58 lists 0x012141A2 in its unwind map; its __ehhandler thunk
// 0x012141AA (mov eax, FuncInfo) is pushed by the parent's EH prologue at 0x00C31F60.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x012141A2, oracle length 8 bytes.
// Grade: landed -- byte-exact (the parent's object, funclet block offset 0x0) and the parent's
//        behaviour test PASS under the Linux lane (Wine + cl 13.10.3077).
// Flags: /O2 /Oy /W3 /EHsc
#include "../src/compiled/00/c3/CMemoryStream_CMemoryStream_00c31f60.cpp"