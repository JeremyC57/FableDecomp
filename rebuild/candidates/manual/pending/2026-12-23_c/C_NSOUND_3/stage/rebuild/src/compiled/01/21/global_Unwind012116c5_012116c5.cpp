// EH unwind funclet @ 0x012116C5 of CSoundEventManager::GetEventStatistics (parent @ 0x00C12300): VC7.1 emits the
// unwind funclets and the __ehhandler thunk of an EH-framed function as one block after the function;
// the linker placed Fable's blocks at 0x0121xxxx. This funclet is 8 bytes at +0x0 of the parent's
// block and is produced by the parent's translation unit, included below (no code of its own).
// Parent evidence: retail FuncInfo 0x0136A6D8 lists 0x012116C5 in its unwind map; its __ehhandler thunk
// 0x012116CD (mov eax, FuncInfo) is pushed by the parent's EH prologue at 0x00C12300.
// Leaf: ?GetEventStatistics@CSoundEventManager@@QAEXPAUCSoundEventStats@@@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x012116C5, oracle length 8 bytes.
// Grade: landed -- byte-exact (the parent's object, funclet block offset 0x0) and the parent's
//        behaviour test PASS under the Linux lane (Wine + cl 13.10.3077).
#include "../src/compiled/00/c1/CPanel_GetItemStatistics_00c12300.cpp"
