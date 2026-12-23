// EH unwind funclet @ 0x01216FA8 of CDynamicOutputPin::CDynamicOutputPin (parent @ 0x00CAB770): VC7.1 emits the
// unwind funclets and the __ehhandler thunk of an EH-framed function as one block after the function;
// the linker placed Fable's blocks at 0x0121xxxx. This funclet is 14 bytes at +0x8 of the parent's
// block and is produced by the parent's translation unit, included below (no code of its own).
// Parent evidence: retail FuncInfo 0x013716F8 lists 0x01216FA8 in its unwind map; its __ehhandler thunk
// 0x01216FB6 (mov eax, FuncInfo) is pushed by the parent's EH prologue at 0x00CAB770.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x01216FA8, oracle length 14 bytes.
// Grade: landed -- byte-exact (the parent's object, funclet block offset 0x8) and the parent's
//        behaviour test PASS under the Linux lane (Wine + cl 13.10.3077).
// Leaf: ??0CDynamicOutputPin@@QAE@PADPAVCBaseFilter@@PAVCCritSec@@PAJPBG@Z
// Flags: /O2 /Oy /W3 /EHsc
#include "../src/compiled/00/ca/CDynamicOutputPin_CDynamicOutputPin_00cab770.cpp"