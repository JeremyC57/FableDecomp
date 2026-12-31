// EH unwind funclet @ 0x01210BD4 of CSoundSystem::CSoundSystem (parent @ 0x00C094A0): VC7.1 emits the
// unwind funclets and the __ehhandler thunk of an EH-framed function as one block after the function;
// the linker placed Fable's blocks at 0x0121xxxx. This funclet is 8 bytes at +0x26 of the parent's
// block and is produced by the parent's translation unit, included below (no code of its own). Unwind state 4; its one call is ~PKCProtectionInstance. It destroys the local PKCProtectionInstance (0x00C0FFE0).
// Parent evidence: retail FuncInfo 0x01369840 lists 0x01210BD4 in its unwind map; its __ehhandler thunk
// 0x01210C1E (mov eax, FuncInfo) is pushed by the parent's EH prologue at 0x00C094A0.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x01210BD4, oracle length 8 bytes.
// Grade: landed -- byte-exact (the parent's object, funclet block offset 0x26) and the parent's
//        behaviour test PASS under the Linux lane (Wine + cl 13.10.3077).
// Flags: /O2 /Oy /W3 /EHsc
#include "../src/compiled/00/c0/CSoundSystem_CSoundSystem_00c094a0.cpp"