// EH unwind funclet @ 0x012161C2 of CSalSw3DVoice::CreateRenderer (parent @ 0x00C55270): VC7.1 emits the
// unwind funclets and the __ehhandler thunk of an EH-framed function as one block after the function;
// the linker placed Fable's blocks at 0x0121xxxx. This funclet is 11 bytes at +0x42 of the parent's
// block and is produced by the parent's translation unit, included below (no code of its own).
// Parent evidence: retail FuncInfo 0x013707A4 lists 0x012161C2 in its unwind map; its __ehhandler thunk
// 0x012161D8 (mov eax, FuncInfo) is pushed by the parent's EH prologue at 0x00C55270.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x012161C2, oracle length 11 bytes.
// Grade: landed -- byte-exact (the parent's object, funclet block offset 0x42) and the parent's
//        behaviour test PASS under the Linux lane (Wine + cl 13.10.3077).
// Leaf: ?CreateRenderer@CSalSw3DVoice@@AAEPAVCSalRender@@W4CHRTFMODE@@@Z
// Flags: /O2 /Oy /W3 /EHsc
#include "../src/compiled/00/c5/CAudioSource_CreateProcessor_00c55270.cpp"
