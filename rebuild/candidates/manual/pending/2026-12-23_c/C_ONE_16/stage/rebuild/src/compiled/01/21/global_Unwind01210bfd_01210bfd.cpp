// EH unwind funclet @ 0x01210BFD of CSoundSystem::CSoundSystem (parent @ 0x00C094A0): VC7.1 emits the
// unwind funclets and the __ehhandler thunk of an EH-framed function as one block after the function;
// the linker placed Fable's blocks at 0x0121xxxx. This funclet is 11 bytes at +0x4f of the parent's
// block and is produced by the parent's translation unit, included below (no code of its own). Unwind state 8: it frees the memory of the new CSoundEventManager when its constructor 0x00C11D00 throws (operator delete 0x00BFE9BC). It frees the memory of the CSoundEventManager (operator delete 0x00BFE9BC).
// Parent evidence: retail FuncInfo 0x01369840 lists 0x01210BFD in its unwind map; its __ehhandler thunk
// 0x01210C1E (mov eax, FuncInfo) is pushed by the parent's EH prologue at 0x00C094A0.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x01210BFD, oracle length 11 bytes.
// Grade: landed -- byte-exact (the parent's object, funclet block offset 0x4f) and the parent's
//        behaviour test PASS under the Linux lane (Wine + cl 13.10.3077).
// Flags: /O2 /Oy /W3 /EHsc
#include "../src/compiled/00/c0/CSoundSystem_CSoundSystem_00c094a0.cpp"