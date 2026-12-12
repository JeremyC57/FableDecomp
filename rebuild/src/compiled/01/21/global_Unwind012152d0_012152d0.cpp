// Flags: /EHsc
// EH unwind funclet @ 0x012152D0 of DecodeXboxAdpcm (parent @ 0x00C425E0): VC7.1 emits the unwind funclets and the
// __ehhandler thunk of an EH-framed function as one block after the function; the linker placed Fable's blocks at 0x0121xxxx.
// This funclet is 8 bytes at +0x0 of the parent's block (lea ecx,[ebp-30h]; jmp ~CImaAdpcmCodec 0x00C5EFB0: the stack
// codec's destructor) and is produced by the parent's translation unit, included below (no code of its own).
// Parent evidence: retail FuncInfo 0x0136F4FC (unwind map 0x0136F4F4: to-state -1, action 0x012152D0); its __ehhandler thunk
// 0x012152D8 (mov eax, FuncInfo) is pushed by the parent's EH prologue at 0x00C425E0.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x012152D0, oracle length 8 bytes.
// Grade: byte-exact as the parent's object, funclet block offset 0x0 (the parent's link test drives the throwing paths).
#include "../src/compiled/00/c4/global_HeroProcessExperienceBlockParry_00c425e0.cpp"