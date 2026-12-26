// EH unwind funclet @ 0x012117F8 of CSoundEventManager::PlayEvent (parent @ 0x00C133D0): VC7.1 emits the
// unwind funclets and the __ehhandler thunk of an EH-framed function as one block after the function;
// the linker placed Fable's blocks at 0x0121xxxx. This funclet is 8 bytes at +0x0 of the parent's
// block and is produced by the parent's translation unit, included below (no code of its own). It destroys the local PKCProtectionInstance (0x00C0FFE0).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x012117F8, oracle length 8 bytes.
// Grade: landed -- byte-exact (the parent's object, funclet block offset 0x0) and the parent's
//        behaviour test PASS under the Linux lane (Wine + DDK 13.10.4035 cl.exe).
// Leaf: ?PlayEvent@CSoundEventManager@@UAEHABVCET@LHA@@ABVCEventPlayOptions@3@@Z
// Flags: /O2 /Oy /W3 /EHsc
#include "../src/compiled/00/c1/unattributed_ResolveSuitEntry00c133d0_00c133d0.cpp"