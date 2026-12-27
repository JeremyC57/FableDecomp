// EH unwind funclet @ 0x012153B5 of CAmbientEmitter::~CAmbientEmitter (parent @ 0x00C44F80): VC7.1 emits the
// unwind funclets and the __ehhandler thunk of an EH-framed function as one block after the function;
// the linker placed Fable's blocks at 0x0121xxxx. This funclet is 11 bytes at +0xb of the parent's
// block and is produced by the parent's translation unit, included below (no code of its own). It destroys the CAmbientEventList at +0x20 (0x00C456B0).
// Parent evidence: retail FuncInfo 0x0136F640 lists 0x012153B5 in its unwind map; its __ehhandler thunk
// 0x012153E9 (mov eax, FuncInfo) is pushed by the parent's EH prologue at 0x00C44F80.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x012153B5, oracle length 11 bytes.
// Grade: landed -- byte-exact (the parent's object, funclet block offset 0xb) and the parent's
//        behaviour test PASS under the Linux lane (Wine + cl 13.10.3077).
// Flags: /O2 /Oy /W3 /EHsc
#include "../src/compiled/00/c4/CAmbientEmitter_CAmbientEmitter_00c44f80.cpp"