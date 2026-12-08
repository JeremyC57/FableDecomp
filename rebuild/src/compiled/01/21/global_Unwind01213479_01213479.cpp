// EH unwind funclet @ 0x01213479 of std::vector::_Xlen (parent @ 0x00C28E50): VC7.1 emits the
// unwind funclets and the __ehhandler thunk of an EH-framed function as one block after the function;
// the linker placed Fable's blocks at 0x0121xxxx. This funclet is 9 bytes at +0x9 of the parent's
// block and is produced by the parent's translation unit, included below (no code of its own).
// Parent evidence: retail FuncInfo 0x0136CDD0 lists 0x01213479 in its unwind map; its __ehhandler thunk
// 0x01213482 (mov eax, FuncInfo) is pushed by the parent's EH prologue at 0x00C28E50.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x01213479, oracle length 9 bytes.
// Grade: landed -- byte-exact (the parent's object, funclet block offset 0x9) and the parent's
//        behaviour test PASS under the Linux lane (Wine + cl 13.10.3077).
// Flags: /EHsc /Gr /MD
// Toolset: rtm-vs2003 (the parent's: the genuine VS .NET 2003 <vector>; the lane default's WinDDK <vector> has no _Xlen). DEF60 run c298: the
//   parent moved onto libpk/PKCHandleBasedMemoryPool.h's Dinkumware view; this funclet row takes the parent's flags and toolset, as the twin
//   0x01213450 / 0x01213459 rows of 0x00C28DC0 do.
#include "../src/compiled/00/c2/stdvector_Xlen_00c28e50.cpp"