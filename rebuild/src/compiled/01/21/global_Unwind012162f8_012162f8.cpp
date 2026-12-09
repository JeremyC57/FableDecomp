// EH unwind funclet @ 0x012162F8 of CSalSwBaseVoice::CSalSwBaseVoice (parent @ 0x00C5B1A0): VC7.1 emits the
// unwind funclets and the __ehhandler thunk of an EH-framed function as one block after the function;
// the linker placed Fable's blocks at 0x0121xxxx. This funclet is 14 bytes at +0x8 of the parent's
// block and is produced by the parent's translation unit, included below (no code of its own).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x012162F8, oracle length 14 bytes.
// mov ecx,[ebp-10h] ; add ecx,0B4h ; jmp ??1CSalSwBuffer@@UAE@XZ (0x00C3E4C0), the m_PlayBuffer cleanup (EH state 1).
// Parent self (NFB27 run u2a): ??0CSalSwBaseVoice@@QAE@XZ (was ??0CSoftwareVoice@@QAE@XZ).
// Grade: landed -- byte-exact (the parent's object, funclet block offset 0x8) and the parent's
//        behaviour test PASS under the Linux lane (Wine + DDK 13.10.4035 cl.exe).
#include "../src/compiled/00/c5/CSoftwareVoice_CSoftwareVoice_00c5b1a0.cpp"