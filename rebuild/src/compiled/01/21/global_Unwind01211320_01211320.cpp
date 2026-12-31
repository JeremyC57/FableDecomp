// EH unwind funclet @ 0x01211320 of CNamedSet::Find (parent @ 0x00C101D0): VC7.1 emits the
// unwind funclets and the __ehhandler thunk of an EH-framed function as one block after the function;
// the linker placed Fable's blocks at 0x0121xxxx. This funclet is 25 bytes at +0x0 of the parent's
// block and is produced by the parent's translation unit, included below (no code of its own). It destroys the temporary CString("") of the comparison when the flag at ebp-14h says that it was made (0x00C0BA40).
// Parent evidence: retail FuncInfo 0x0136A0BC lists 0x01211320 in its unwind map; its __ehhandler thunk
// 0x01211339 (mov eax, FuncInfo) is pushed by the parent's EH prologue at 0x00C101D0.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x01211320, oracle length 25 bytes.
// Grade: landed -- byte-exact (the parent's object, funclet block offset 0x0) and the parent's
//        behaviour test PASS under the Linux lane (Wine + cl 13.10.3077).
// Flags: /O2 /Oy /W3 /EHsc
#include "../src/compiled/00/c1/CNamedSet_Find_00c101d0.cpp"