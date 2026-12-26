// EH unwind funclet @ 0x0121537F of CAmbientEmitter::CAmbientEmitter (parent @ 0x00C44EB0): VC7.1 emits the
// unwind funclets and the __ehhandler thunk of an EH-framed function as one block after the function;
// the linker placed Fable's blocks at 0x0121xxxx. This funclet is 8 bytes at +0x16 of the parent's
// block and is produced by the parent's translation unit, included below (no code of its own). It destroys the PKCTRUnkeyedList<CSoundResource> part of the member under construction (0x00C452C0).
// Parent evidence: retail FuncInfo 0x0136F5F4 lists 0x0121537F in its unwind map; its __ehhandler thunk
// 0x012153A0 (mov eax, FuncInfo) is pushed by the parent's EH prologue at 0x00C44EB0.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0121537F, oracle length 8 bytes.
// Grade: landed -- byte-exact (the parent's object, funclet block offset 0x16) and the parent's
//        behaviour test PASS under the Linux lane (Wine + cl 13.10.3077).
// Flags: /O2 /Oy /W3 /EHsc
#include "../src/compiled/00/c4/CAmbientEmitter_CAmbientEmitter_00c44eb0.cpp"