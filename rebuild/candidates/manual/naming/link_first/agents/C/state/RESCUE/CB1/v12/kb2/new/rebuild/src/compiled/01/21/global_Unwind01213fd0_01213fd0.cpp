// EH unwind funclet @ 0x01213FD0 of PKCTRList<CLoadMessage>::ForEach (parent @ 0x00C30BE0): VC7.1 emits the
// unwind funclets and the __ehhandler thunk of an EH-framed function as one block after the function;
// the linker placed Fable's blocks at 0x0121xxxx. This funclet is 8 bytes at +0x0 of the parent's
// block and is produced by the parent's translation unit, included below (no code of its own). It destroys the PKCTRItemAdapter<CLoadMessage> at ebp-0x14 (0x00C30C30).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x01213FD0, oracle length 8 bytes.
// Grade: landed -- byte-exact (the parent's object, funclet block offset 0x0) and the parent's
//        behaviour test PASS under the Linux lane (Wine + DDK 13.10.4035 cl.exe).
// Leaf: ?ForEach@?$PKCTRList@UCLoadMessage@@@@UAEXPAX@Z
// Flags: /O2 /Oy /W3 /EHsc
#include "../src/compiled/00/c3/unattributed_Call00c30be0_00c30be0.cpp"