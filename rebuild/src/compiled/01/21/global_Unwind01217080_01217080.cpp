// EH unwind funclet @ 0x01217080 of CBasePin::CBasePin (parent @ 0x00CAC070): VC7.1 emits the
// unwind funclets and the __ehhandler thunk of an EH-framed function as one block after the function;
// the linker placed Fable's blocks at 0x0121xxxx. This funclet is 8 bytes at +0x0 of the parent's
// block and is produced by the parent's translation unit, included below (no code of its own).
// Parent evidence: retail FuncInfo 0x013717FC lists 0x01217080 in its unwind map; its __ehhandler thunk
// 0x01217093 (mov eax, FuncInfo) is pushed by the parent's EH prologue at 0x00CAC070.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x01217080, oracle length 8 bytes.
// Grade: landed -- byte-exact (the parent's object, funclet block offset 0x0) and the parent's
//        behaviour test PASS under the Linux lane (Wine + cl 13.10.3077).
// Leaf: ??0CBasePin@@QAE@PAGPAVCBaseFilter@@PAVCCritSec@@PAJPBGW4_PinDirection@@@Z
// Flags: /O2 /Oy /W3 /EHsc
#include "../src/compiled/00/ca/CBasePin_CBasePin_00cac070.cpp"