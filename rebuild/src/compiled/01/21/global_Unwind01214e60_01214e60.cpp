// EH unwind funclet @ 0x01214E60 of CAudioBankTableReader::Load (parent @ 0x00C3BB50): VC7.1 emits the
// unwind funclets and the __ehhandler thunk of an EH-framed function as one block after the function;
// the linker placed Fable's blocks at 0x0121xxxx. This funclet is 11 bytes at +0x0 of the parent's
// block and is produced by the parent's translation unit, included below (no code of its own). It destroys the local CString (0x00C0BA40).
// Parent evidence: retail FuncInfo 0x0136EFF4 lists 0x01214E60 in its unwind map; its __ehhandler thunk
// 0x01214E6B (mov eax, FuncInfo) is pushed by the parent's EH prologue at 0x00C3BB50.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x01214E60, oracle length 11 bytes.
// Grade: landed -- byte-exact (the parent's object, funclet block offset 0x0) and the parent's
//        behaviour test PASS under the Linux lane (Wine + cl 13.10.3077).
// Flags: /O2 /Oy /W3 /EHsc /GS
#include "../src/compiled/00/c3/CAudioBankTableReader_Load_00c3bb50.cpp"