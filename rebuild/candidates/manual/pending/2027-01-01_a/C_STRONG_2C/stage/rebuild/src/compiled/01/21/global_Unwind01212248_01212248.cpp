// EH unwind funclet @ 0x01212248 of _unattributed::unattributed_DispatchMessageCMailboxQueue00c1b030_00c1b030 (parent @ 0x00C1B030): VC7.1 emits the
// unwind funclets and the __ehhandler thunk of an EH-framed function as one block after the function;
// the linker placed Fable's blocks at 0x0121xxxx. This funclet is 8 bytes at +0x8 of the parent's
// block and is produced by the parent's translation unit, included below (no code of its own).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x01212248, oracle length 8 bytes.
// Grade: landed -- byte-exact (the parent's object, funclet block offset 0x8) and the parent's
//        behaviour test PASS under the Linux lane (Wine + DDK 13.10.4035 cl.exe).
// Flags: /O2 /Oy /W3 /EHsc /Ob1
#include "../src/compiled/00/c1/PKCMailbox_Receive_00c1b030.cpp"