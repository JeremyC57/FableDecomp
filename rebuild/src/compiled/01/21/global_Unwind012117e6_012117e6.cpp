// EH unwind funclet @ 0x012117E6 of _unattributed::unattributed_LoadLayer00c13310_00c13310 (parent @ 0x00C13310): VC7.1 emits the
// unwind funclets and the __ehhandler thunk of an EH-framed function as one block after the function;
// the linker placed Fable's blocks at 0x0121xxxx. This funclet is 8 bytes at +0x0 of the parent's
// block and is produced by the parent's translation unit, included below (no code of its own).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x012117E6, oracle length 8 bytes.
// Grade: landed -- byte-exact (the parent's object, funclet block offset 0x0) and the parent's
//        behaviour test PASS under the Linux lane (Wine + DDK 13.10.4035 cl.exe).
// Leaf: ?PlaySoundList@CSoundEventManager@@QAEJPAUCObject_00c196a0@@ABVCEventPlayOptions@LHA@@@Z
// Flags: /O2 /Oy /W3 /EHsc
#include "../src/compiled/00/c1/unattributed_LoadLayer00c13310_00c13310.cpp"