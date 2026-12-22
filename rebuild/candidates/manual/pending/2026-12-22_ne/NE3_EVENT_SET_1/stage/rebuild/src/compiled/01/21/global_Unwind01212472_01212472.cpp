// EH unwind funclet @ 0x01212472 of CAudioResources::UpdateSourcePositions (parent @ 0x00C1C460): VC7.1 emits the
// unwind funclets and the __ehhandler thunk of an EH-framed function as one block after the function;
// the linker placed Fable's blocks at 0x0121xxxx. This funclet (11 bytes) and its __ehhandler thunk (10 bytes) are the
// whole 21-byte block, at +0x0 of the parent's block, and are produced by the parent's translation unit, included below
// (no code of its own).
// Parent evidence: retail FuncInfo 0x0136BBA0 (magic 0x19930520, maxState 1) lists 0x01212472 as its only unwind action
// (lea ecx, [ebp-0xCC]: the parent's local destroyed on unwind); its __ehhandler thunk 0x0121247D (mov eax, FuncInfo) is
// pushed by the parent's EH prologue at 0x00C1C460.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x01212472, oracle length 21 bytes.
// Grade: landed -- byte-exact (the parent's object, funclet block offset 0x0) and the parent's
//        behaviour test PASS under the Linux lane (Wine + cl 13.10.3077).
// Leaf: ?UpdateSourcePositions@CAudioResources@@QAEXXZ
// Flags: /O2 /Oy /W3 /EHsc /Gr /d2inlT1
#include "../src/compiled/00/c1/CAudioResources_UpdateSourcePositions_00c1c460.cpp"
