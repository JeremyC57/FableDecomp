// EH unwind funclet @ 0x01215208 of CSalSwBaseVoice::~CSalSwBaseVoice (parent @ 0x00C3F490): VC7.1 emits the
// unwind funclets and the __ehhandler thunk of an EH-framed function as one block after the function;
// the linker placed Fable's blocks at 0x0121xxxx. This funclet is 14 bytes at +0x8 of the parent's
// block and is produced by the parent's translation unit, included below (no code of its own):
// the m_PlayBuffer cleanup, lea ecx,[this+0B4h] ; jmp ??1CSalSwBuffer@@UAE@XZ (0x00C3E4C0).
// Parent evidence: retail FuncInfo 0x0136F420 lists 0x01215208 in its unwind map; its __ehhandler thunk
// 0x01215216 (mov eax, FuncInfo) is pushed by the parent's EH prologue at 0x00C3F490.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x01215208, oracle length 14 bytes.
// Parent self (NFB26 run u1): ??1CSalSwBaseVoice@@UAE@XZ (was ??1CVtable_012b5c60@@UAE@XZ).
// Grade: landed -- byte-exact (the parent's object, funclet block offset 0x8) and the parent's
//        behaviour test PASS under the Linux lane (Wine + cl 13.10.3077).
#include "../src/compiled/00/c3/CVtable012b5c60_CVtable012b5c60_00c3f490.cpp"
