// EH unwind funclet @ 0x01214787 of CConstraintRepeat_00c38470::CConstraintRepeat_00c38470 (parent @ 0x00C38570): VC7.1 emits the
// unwind funclets and the __ehhandler thunk of an EH-framed function as one block after the function;
// the linker placed Fable's blocks at 0x0121xxxx. This funclet is 11 bytes at +0x8 of the parent's
// block and is produced by the parent's translation unit, included below (no code of its own).
// Parent evidence: retail FuncInfo 0x0136E7D0 lists 0x01214787 in its unwind map; its __ehhandler thunk
// 0x01214792 (mov eax, FuncInfo) is pushed by the parent's EH prologue at 0x00C38570.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x01214787, oracle length 11 bytes.
// Grade: landed -- byte-exact (the parent's object, funclet block offset 0x8) and the parent's
//        behaviour test PASS under the Linux lane (Wine + cl 13.10.3077).
// Leaf: ??0CConstraintRepeat_00c38470@@QAE@PAUCProgram_00c38470@@PAXM@Z
// Flags: /O2 /Oy /W3 /EHsc
#include "../src/compiled/00/c3/CConstraintRepeat00c38470_CConstraintRepeat00c38470_00c38570.cpp"