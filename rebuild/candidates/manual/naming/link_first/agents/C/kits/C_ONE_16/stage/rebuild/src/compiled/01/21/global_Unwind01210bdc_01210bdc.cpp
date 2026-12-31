// EH unwind funclet @ 0x01210BDC of CSoundSystem::CSoundSystem (parent @ 0x00C094A0): VC7.1 emits the
// unwind funclets and the __ehhandler thunk of an EH-framed function as one block after the function;
// the linker placed Fable's blocks at 0x0121xxxx. This funclet is 11 bytes at +0x2e of the parent's
// block and is produced by the parent's translation unit, included below (no code of its own). Unwind state 5: it frees the memory of the new CForwardingFileManager when its constructor 0x00C1B950 throws (operator delete 0x00BFE9BC). It frees the memory of the file manager built from the setup record (operator delete 0x00BFE9BC).
// Parent evidence: retail FuncInfo 0x01369840 lists 0x01210BDC in its unwind map; its __ehhandler thunk
// 0x01210C1E (mov eax, FuncInfo) is pushed by the parent's EH prologue at 0x00C094A0.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x01210BDC, oracle length 11 bytes.
// Grade: landed -- byte-exact (the parent's object, funclet block offset 0x2e) and the parent's
//        behaviour test PASS under the Linux lane (Wine + cl 13.10.3077).
// Flags: /O2 /Oy /W3 /EHsc
#include "../src/compiled/00/c0/CSoundSystem_CSoundSystem_00c094a0.cpp"