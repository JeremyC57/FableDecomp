// EH unwind funclet @ 0x012143E7 of PKCThreadManager::PKCThreadManager (parent @ 0x00C355E0): VC7.1 emits the
// unwind funclets and the __ehhandler thunk of an EH-framed function as one block after the function;
// the linker placed Fable's blocks at 0x0121xxxx. This funclet is 11 bytes at +0x0 of the parent's
// block and is produced by the parent's translation unit, included below (no code of its own).
// Leaf: ??0PKCThreadManager@@QAE@PAXPBUPKCThreadParams@@@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x012143E7, oracle length 11 bytes.
// Grade: landed -- byte-exact (the parent's object, funclet block offset 0x0) and the parent's
//        behaviour test PASS under the Linux lane (Wine + DDK 13.10.4035 cl.exe).
#include "../src/compiled/00/c3/PKCThreadManager_CWorkerThread00c355e0ctor_00c355e0.cpp"
