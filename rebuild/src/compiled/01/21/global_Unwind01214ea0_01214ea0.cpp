// EH unwind funclet @ 0x01214EA0 of CAsyncFileReader::ReadRemote (parent @ 0x00C3BF30): VC7.1 emits the
// unwind funclets and the __ehhandler thunk of an EH-framed function as one block after the function;
// the linker placed Fable's blocks at 0x0121xxxx. This funclet is 8 bytes at +0x10 of the parent's
// block and is produced by the parent's translation unit, included below (no code of its own).
// Parent evidence: retail FuncInfo 0x0136F054 lists 0x01214EA0 in its unwind map; its __ehhandler thunk
// 0x01214EB0 (mov eax, FuncInfo) is pushed by the parent's EH prologue at 0x00C3BF30.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x01214EA0, oracle length 8 bytes.
// Grade: landed -- byte-exact (the parent's object, funclet block offset 0x10) and the parent's
//        behaviour test PASS under the Linux lane (Wine + cl 13.10.3077).
// Flags: /O2 /Oy /W3 /EHsc
#include "../src/compiled/00/c3/CAsyncFileReader_ReadRemote_00c3bf30.cpp"