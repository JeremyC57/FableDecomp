// EH unwind funclet @ 0x01213406 of _unattributed::unattributed_CPlaybackLogStatus00c27760_00c27760 (parent @ 0x00C27760): VC7.1 emits the
// unwind funclets and the __ehhandler thunk of an EH-framed function as one block after the function;
// the linker placed Fable's blocks at 0x0121xxxx. This funclet is 25 bytes at +0x10 of the parent's
// block and is produced by the parent's translation unit, included below (no code of its own).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x01213406, oracle length 25 bytes.
// Grade: landed -- byte-exact (the parent's object, funclet block offset 0x10) and the parent's
//        behaviour test PASS under the Linux lane (Wine + DDK 13.10.4035 cl.exe).
// Leaf: ?GetStatus@CCodaPlayback@@QAE?AVCString@@XZ
// Flags: /O2 /Oy /W3 /EHsc
#include "../src/compiled/00/c2/unattributed_CPlaybackLogStatus00c27760_00c27760.cpp"