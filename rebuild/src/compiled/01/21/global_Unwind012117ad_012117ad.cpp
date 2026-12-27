// EH unwind funclet @ 0x012117AD of CSoundEventManager::PlayEvent (parent @ 0x00C12E50): VC7.1 emits the unwind funclets and the
// __ehhandler thunk of an EH-framed function as one block after the function; the linker placed Fable's blocks at 0x0121xxxx. This
// funclet (11 bytes: mov eax, [ebp-0x68] ; push eax ; call operator delete ; pop ecx ; ret -- the `new CPooledResource` storage freed
// when its constructor throws, state 1) and the __ehhandler thunk (10 bytes: mov eax, FuncInfo 0x0136A898 ; jmp __CxxFrameHandler) are
// 21 bytes at +0x8 of the parent's block, and are produced by the parent's translation unit, included below (no code of its own).
// Parent evidence: the parent's EH prologue at 0x00C12E50 pushes __ehhandler 0x012117B8, this row's +0xB.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x012117AD, oracle length 21 bytes.
// Grade: landed -- byte-exact (the parent's object, funclet block offset 0x8) and the parent's
//        behaviour test PASS under the Linux lane (Wine + cl 13.10.3077).
// Leaf: ?PlayEvent@CSoundEventManager@@UAEHAAVCBank@LHA@@IIABVCEventPlayOptions@3@@Z
// Flags: /O2 /Oy /W3 /EHsc
#include "../src/compiled/00/c1/CSoundEventManager_PlayEvent_00c12e50.cpp"