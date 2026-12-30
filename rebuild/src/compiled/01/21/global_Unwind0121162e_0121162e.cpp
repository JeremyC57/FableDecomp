// EH unwind funclet @ 0x0121162E of CSoundEventManager::CSoundEventManager (parent @ 0x00C11D00): VC7.1 emits the
// unwind funclets and the __ehhandler thunk of an EH-framed function as one block after the function;
// the linker placed Fable's blocks at 0x0121xxxx. This funclet is 11 bytes at +0x0 of the parent's
// block and is produced by the parent's translation unit, included below (no code of its own). It destroys the CSoundEventSet at +0x2C (0x00C22520).
// Parent evidence: retail FuncInfo 0x0136A624 lists 0x0121162E in its unwind map; its __ehhandler thunk
// 0x01211673 (mov eax, FuncInfo) is pushed by the parent's EH prologue at 0x00C11D00.
// Leaf: ??0CSoundEventManager@@QAE@PAUCSoundSystem@@JJJMMPAUCSteeringWorldEntry@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0121162E, oracle length 11 bytes.
// Grade: landed -- byte-exact (the parent's object, funclet block offset 0x0) and the parent's
//        behaviour test PASS under the Linux lane (Wine + cl 13.10.3077).
// Flags: /O2 /Oy /W3 /EHsc
#include "../src/compiled/00/c1/CSoundEventManager_CSoundEventManager_00c11d00.cpp"
