// EH unwind funclet @ 0x012117A5 of CSoundEventManager::PlayEvent (parent @ 0x00C12E50): VC7.1 emits the unwind funclets and the
// __ehhandler thunk of an EH-framed function as one block after the function; the linker placed Fable's blocks at 0x0121xxxx. This
// funclet is 8 bytes at +0x0 of the parent's block (lea ecx, [ebp-0x64] ; jmp: the library lock guard's destructor, state 0) and is
// produced by the parent's translation unit, included below (no code of its own).
// Parent evidence: the parent's EH prologue at 0x00C12E50 pushes __ehhandler 0x012117B8 (`push 0x012117B8`, the block's thunk at +0x13,
// `mov eax, 0x0136A898` = FuncInfo); the block is 0x012117A5 (8) + 0x012117AD (21) = 29 bytes.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x012117A5, oracle length 8 bytes.
// Grade: landed -- byte-exact (the parent's object, funclet block offset 0x0) and the parent's
//        behaviour test PASS under the Linux lane (Wine + cl 13.10.3077).
// Leaf: ?PlayEvent@CSoundEventManager@@UAEHAAVCBank@LHA@@IIABVCEventPlayOptions@3@@Z
// Flags: /O2 /Oy /W3 /EHsc
#include "../src/compiled/00/c1/CSoundEventManager_PlayEvent_00c12e50.cpp"