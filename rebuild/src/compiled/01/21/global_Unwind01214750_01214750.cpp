// EH unwind funclet @ 0x01214750 of _unattributed::unattributed_Register00c38410_00c38410 (parent @ 0x00C38410): VC7.1 emits the
// unwind funclets and the __ehhandler thunk of an EH-framed function as one block after the function;
// the linker placed Fable's blocks at 0x0121xxxx. This funclet is 8 bytes at +0x0 of the parent's
// block and is produced by the parent's translation unit, included below (no code of its own).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x01214750, oracle length 8 bytes.
// Grade: landed -- byte-exact (the parent's object, funclet block offset 0x0) and the parent's
//        behaviour test PASS under the Linux lane (Wine + DDK 13.10.4035 cl.exe).
// Leaf: ?DeleteMe@CConstraintRepeat_00c38470@@UAEXXZ
// Flags: /O2 /Oy /W3 /EHsc
#include "../src/compiled/00/c3/unattributed_Register00c38410_00c38410.cpp"