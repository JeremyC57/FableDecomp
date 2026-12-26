// EH unwind funclet @ 0x0121558A of CRegionMap::~CRegionMap (parent @ 0x00C46860): VC7.1 emits the
// unwind funclets and the __ehhandler thunk of an EH-framed function as one block after the function;
// the linker placed Fable's blocks at 0x0121xxxx. This funclet is 11 bytes at +0x0 of the parent's
// block and is produced by the parent's translation unit, included below (no code of its own). It destroys the CRegionNodeList at +0x04 (0x00C46D30).
// Parent evidence: retail FuncInfo 0x0136F838 lists 0x0121558A in its unwind map; its __ehhandler thunk
// 0x0121559D (mov eax, FuncInfo) is pushed by the parent's EH prologue at 0x00C46860.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0121558A, oracle length 11 bytes.
// Grade: landed -- byte-exact (the parent's object, funclet block offset 0x0) and the parent's
//        behaviour test PASS under the Linux lane (Wine + cl 13.10.3077).
// Flags: /O2 /Oy /W3 /EHsc
#include "../src/compiled/00/c4/CRegionMap_CRegionMap_00c46860.cpp"