// EH unwind funclet @ 0x012162F0 of CSalSwBaseVoice::CSalSwBaseVoice (parent @ 0x00C5B1A0): VC7.1 emits the
// unwind funclets and the __ehhandler thunk of an EH-framed function as one block after the function;
// the linker placed Fable's blocks at 0x0121xxxx. This funclet is 8 bytes at +0x0 of the parent's
// block and is produced by the parent's translation unit, included below (no code of its own).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x012162F0, oracle length 8 bytes.
// mov ecx,[ebp-10h] ; jmp ??1CSalBaseVoice@@UAE@XZ (0x00C3F3D0), the base-subobject cleanup (EH state 0).
// Parent self (NFB27 run u2a): ??0CSalSwBaseVoice@@QAE@XZ (was ??0CSoftwareVoice@@QAE@XZ).
// Grade: landed -- byte-exact (the parent's object, funclet block offset 0x0) and the parent's
//        behaviour test PASS under the Linux lane (Wine + DDK 13.10.4035 cl.exe).
#include "../src/compiled/00/c5/CSoftwareVoice_CSoftwareVoice_00c5b1a0.cpp"