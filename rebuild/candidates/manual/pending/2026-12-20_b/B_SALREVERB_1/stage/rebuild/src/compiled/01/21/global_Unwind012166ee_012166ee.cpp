// EH unwind funclet @ 0x012166EE of CFloatReverbEngine::~CFloatReverbEngine (parent @ 0x00C6AE90): VC7.1 emits the
// unwind funclets and the __ehhandler thunk of an EH-framed function as one block after the function;
// the linker placed Fable's blocks at 0x0121xxxx. This funclet is 14 bytes at +0xe of the parent's
// block and is produced by the parent's translation unit, included below (no code of its own).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x012166EE, oracle length 14 bytes.
// Grade: landed -- byte-exact (the parent's object, funclet block offset 0xe) and the parent's
//        behaviour test PASS under the Linux lane (Wine + DDK 13.10.4035 cl.exe).
// Leaf: ??1CFloatReverbEngine@@QAE@XZ
// Flags: /O2 /Oy /W3 /EHsc
#include "../src/compiled/00/c6/unattributed_CVsyncCallbackTimer00c6ae90_00c6ae90.cpp"
