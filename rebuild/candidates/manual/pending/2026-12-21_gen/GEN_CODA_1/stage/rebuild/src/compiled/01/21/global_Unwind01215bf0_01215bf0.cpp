// EH unwind funclet @ 0x01215BF0 of CCodaFrameStreamer_00c49650::CCodaFrameStreamer_00c49650 (parent @ 0x00C49820): VC7.1 emits the
// unwind funclets and the __ehhandler thunk of an EH-framed function as one block after the function;
// the linker placed Fable's blocks at 0x0121xxxx. This funclet is 11 bytes at +0x13 of the parent's
// block and is produced by the parent's translation unit, included below (no code of its own).
// Parent evidence: retail FuncInfo 0x01370044 lists 0x01215BF0 in its unwind map; its __ehhandler thunk
// 0x01215C21 (mov eax, FuncInfo) is pushed by the parent's EH prologue at 0x00C49820.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x01215BF0, oracle length 11 bytes.
// Grade: landed -- byte-exact (the parent's object, funclet block offset 0x13) and the parent's
//        behaviour test PASS under the Linux lane (Wine + cl 13.10.3077).
// Flags: /O2 /Oy /W3 /EHsc
#include "../src/compiled/00/c4/CCodaFrameStreamer00c49650_CCodaFrameStreamer00c49650_00c49820.cpp"