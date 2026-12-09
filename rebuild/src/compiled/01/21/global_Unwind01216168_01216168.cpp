// EH unwind funclet @ 0x01216168 of CSalSw3DVoice::~CSalSw3DVoice (parent @ 0x00C55130): VC7.1 emits the
// unwind funclets and the __ehhandler thunk of an EH-framed function as one block after the function;
// the linker placed Fable's blocks at 0x0121xxxx. This funclet is 14 bytes at +0x8 of the parent's
// block and is produced by the parent's translation unit, included below (no code of its own).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x01216168, oracle length 14 bytes.
// Grade: landed -- byte-exact (the parent's object, funclet block offset 0x8) and the parent's
//        behaviour test PASS under the Linux lane (Wine + DDK 13.10.4035 cl.exe).
// NFB26 run u1: parent self ??1CSalSw3DVoice@@UAE@XZ (was ??1CLandscapeBackgroundTreeNode@@QAE@XZ); this funclet is the m_FrameBuffer
//   cleanup, add ecx,1F0h ; jmp ??1CSalSwBuffer@@UAE@XZ (0x00C3E4C0).
#include "../src/compiled/00/c5/CLandscapeBackgroundTreeNode_CLandscapeBackgroundTreeNode_00c55130.cpp"