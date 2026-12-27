// EH unwind funclet @ 0x0121171F of CSoundEventManager::GetPlayingEventCount (parent @ 0x00C12680): VC7.1 emits the
// unwind funclets and the __ehhandler thunk of an EH-framed function as one block after the function;
// the linker placed Fable's blocks at 0x0121xxxx. This funclet is 8 bytes at +0x0 of the parent's
// block and is produced by the parent's translation unit, included below (no code of its own).
// Parent evidence: retail FuncInfo 0x0136A78C lists 0x0121171F in its unwind map; its __ehhandler thunk
// 0x01211727 (mov eax, FuncInfo) is pushed by the parent's EH prologue at 0x00C12680.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0121171F, oracle length 8 bytes.
// Grade: landed -- byte-exact (the parent's object, funclet block offset 0x0) and the parent's
//        behaviour test PASS under the Linux lane (Wine + cl 13.10.3077).
// Flags: /O2 /Oy /W3 /EHsc
#include "../src/compiled/00/c1/CSoundEventManager_CountPlayingEvents_00c12680.cpp"