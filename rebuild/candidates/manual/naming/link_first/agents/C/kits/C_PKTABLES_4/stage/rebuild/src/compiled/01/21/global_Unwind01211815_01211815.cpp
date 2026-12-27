// EH unwind funclet @ 0x01211815 of CSoundEventManager::~CSoundEventManager (parent @ 0x00C13470): VC7.1 emits the
// unwind funclets and the __ehhandler thunk of an EH-framed function as one block after the function;
// the linker placed Fable's blocks at 0x0121xxxx. This funclet is 14 bytes at +0xb of the parent's
// block and is produced by the parent's translation unit, included below (no code of its own). It destroys the CFader at +0x7D8 (0x00C25E90).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x01211815, oracle length 14 bytes.
// Grade: landed -- byte-exact (the parent's object, funclet block offset 0xb) and the parent's
//        behaviour test PASS under the Linux lane (Wine + DDK 13.10.4035 cl.exe).
// Flags: /O2 /Oy /W3 /EHsc
#include "../src/compiled/00/c1/CSoundEventManager_CSoundEventManager_00c13470.cpp"