// EH unwind funclet @ 0x01211240 of PKCTRList<CDriverGroup>::ForEach (parent @ 0x00C0FAE0): VC7.1 emits the
// unwind funclets and the __ehhandler thunk of an EH-framed function as one block after the function;
// the linker placed Fable's blocks at 0x0121xxxx. This funclet is 8 bytes at +0x0 of the parent's
// block and is produced by the parent's translation unit, included below (no code of its own). It destroys the PKCTRItemAdapter<CDriverGroup> at ebp-0x14 (0x00C0FB30).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x01211240, oracle length 8 bytes.
// Grade: landed -- byte-exact (the parent's object, funclet block offset 0x0) and the parent's
//        behaviour test PASS under the Linux lane (Wine + DDK 13.10.4035 cl.exe).
// Leaf: ?ForEach@?$PKCTRList@UCDriverGroup@@@@UAEXPAX@Z
// Flags: /O2 /Oy /W3 /EHsc
#include "../src/compiled/00/c0/unattributed_Call00c0fae0_00c0fae0.cpp"