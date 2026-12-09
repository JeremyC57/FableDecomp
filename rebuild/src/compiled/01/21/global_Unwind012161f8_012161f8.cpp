// EH unwind funclet @ 0x012161F8 of CSalSw3DVoice::CSalSw3DVoice (parent @ 0x00C555E0): VC7.1 emits the
// unwind funclets and the __ehhandler thunk of an EH-framed function as one block after the function;
// the linker placed Fable's blocks at 0x0121xxxx. This funclet is 14 bytes at +0x8 of the parent's
// block and is produced by the parent's translation unit, included below (no code of its own).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x012161F8, oracle length 14 bytes.
// mov ecx,[ebp-10h] ; add ecx,1F0h ; jmp ??1CSalSwBuffer@@UAE@XZ (0x00C3E4C0), the m_FrameBuffer cleanup (EH state 1).
// Parent self (NFB27 run u2a): ??0CSalSw3DVoice@@QAE@XZ (was ??0CLandscapeBackgroundTreeNode_00c555e0@@QAE@XZ).
// Grade: landed -- byte-exact (the parent's object, funclet block offset 0x8) and the parent's
//        behaviour test PASS under the Linux lane (Wine + DDK 13.10.4035 cl.exe).
#include "../src/compiled/00/c5/unattributed_CLandscapeBackgroundTreeNode00c555e0ctor_00c555e0.cpp"