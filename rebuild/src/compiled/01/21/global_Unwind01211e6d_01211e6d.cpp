// EH unwind funclet @ 0x01211E6D of LoadBankByFormat (parent @ 0x00C174A0): VC7.1 emits the
// unwind funclets and the __ehhandler thunk of an EH-framed function as one block after the function;
// the linker placed Fable's blocks at 0x0121xxxx. This funclet is 11 bytes at +0x16 of the parent's
// block and is produced by the parent's translation unit, included below (no code of its own).
// Parent evidence: retail FuncInfo 0x0136B28C lists 0x01211E6D in its unwind map; its __ehhandler thunk
// 0x01211E78 (mov eax, FuncInfo) is pushed by the parent's EH prologue at 0x00C174A0.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x01211E6D, oracle length 11 bytes.
// Grade: landed -- byte-exact (the parent's object, funclet block offset 0x16) and the parent's
//        behaviour test PASS under the Linux lane (Wine + cl 13.10.3077).
// Flags: /O2 /Oy /W3 /EHsc /GS
#include "../src/compiled/00/c1/global_LoadBankFile_00c174a0.cpp"