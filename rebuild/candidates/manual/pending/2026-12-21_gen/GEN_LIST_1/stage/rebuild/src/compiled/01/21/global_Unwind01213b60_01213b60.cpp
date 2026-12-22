// EH unwind funclet @ 0x01213B60 of CVtable_012b47d0::CVtable012b47d0_CVtable012b47d0_00c2dfe0 (parent @ 0x00C2DFE0): VC7.1 emits the
// unwind funclets and the __ehhandler thunk of an EH-framed function as one block after the function;
// the linker placed Fable's blocks at 0x0121xxxx. This funclet is 8 bytes at +0x0 of the parent's
// block and is produced by the parent's translation unit, included below (no code of its own).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x01213B60, oracle length 8 bytes.
// Grade: landed -- byte-exact (the parent's object, funclet block offset 0x0) and the parent's
//        behaviour test PASS under the Linux lane (Wine + DDK 13.10.4035 cl.exe).
// Leaf: ??0CSegmentList@@QAE@PAUPKCTRAllocator@@@Z
// Flags: /O2 /Oy /W3 /EHsc
#include "../src/compiled/00/c2/CSegmentList_CSegmentList_00c2dfe0.cpp"