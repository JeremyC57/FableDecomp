// EH unwind funclet @ 0x01210E95 of CAudioParamBlock::GetGainSendFader (parent @ 0x00C0AF90, slot 1 of the table 0x012B1E84): VC7.1
// emits the unwind funclets and the __ehhandler thunk of an EH-framed function as one block after the function;
// the linker placed Fable's blocks at 0x0121xxxx. This funclet is 8 bytes at +0x0 of the parent's
// block (`lea ecx,[ebp-14h] ; jmp ~PKCProtectionInstance`) and is produced by the parent's translation unit, included below
// (no code of its own).
// Parent evidence: retail FuncInfo 0x01369B5C lists 0x01210E95 in its unwind map; its __ehhandler thunk
// 0x01210E9D (mov eax, FuncInfo) is pushed by the parent's EH prologue at 0x00C0AF90.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x01210E95, oracle length 8 bytes.
// Grade: byte-exact (the parent's object, funclet block offset 0x0) and the parent's behaviour test PASS under the Linux
//        lane (Wine + cl 13.10.3077). Lands after its parent 0x00C0AF90 (the include is the parent's landed file).
// Flags: /O2 /Oy /W3 /EHsc
#include "../src/compiled/00/c0/CAudioParamBlock_GetGainTarget_00c0af90.cpp"