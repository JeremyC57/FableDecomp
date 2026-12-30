// EH unwind funclet @ 0x01211639 of CSoundEventManager::CSoundEventManager (parent @ 0x00C11D00): VC7.1 emits the
// unwind funclets and the __ehhandler thunk of an EH-framed function as one block after the function;
// the linker placed Fable's blocks at 0x0121xxxx. This funclet is 14 bytes at +0xb of the parent's
// block and is produced by the parent's translation unit, included below (no code of its own). It destroys the CFader at +0x7D8 (0x00C25E90).
// Parent evidence: retail FuncInfo 0x0136A624 lists 0x01211639 in its unwind map; its __ehhandler thunk
// 0x01211673 (mov eax, FuncInfo) is pushed by the parent's EH prologue at 0x00C11D00.
// Leaf: ??0CSoundEventManager@@QAE@PAUCSoundSystem@@JJJMMPAUCSteeringWorldEntry@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x01211639, oracle length 14 bytes.
// Grade: landed -- byte-exact (the parent's object, funclet block offset 0xb) and the parent's
//        behaviour test PASS under the Linux lane (Wine + cl 13.10.3077).
// Flags: /O2 /Oy /W3 /EHsc
#include "../src/compiled/00/c1/CSoundEventManager_CSoundEventManager_00c11d00.cpp"
