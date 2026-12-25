// EH unwind funclet @ 0x01212C5A of CSoundEventSet::CSoundEventSet (parent @ 0x00C222D0): VC7.1 emits the
// unwind funclets and the __ehhandler thunk of an EH-framed function as one block after the function;
// the linker placed Fable's blocks at 0x0121xxxx. This funclet is 8 bytes at +0x110 of the parent's
// block and is produced by the parent's translation unit, included below (no code of its own). It destroys the PKCTRMultiKeyedList<CStreamBuffer, unsigned long, &CStreamBuffer::GetUsers> part of the member under construction (0x00C227E0).
// Parent evidence: retail FuncInfo 0x0136C528 lists 0x01212C5A in its unwind map; its __ehhandler thunk
// 0x01212CA2 (mov eax, FuncInfo) is pushed by the parent's EH prologue at 0x00C222D0.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x01212C5A, oracle length 8 bytes.
// Grade: landed -- byte-exact (the parent's object, funclet block offset 0x110) and the parent's
//        behaviour test PASS under the Linux lane (Wine + cl 13.10.3077).
// Leaf: ??0CSoundEventSet@@QAE@JJJ@Z
// Flags: /O2 /Oy /W3 /EHsc
#include "../src/compiled/00/c2/CSoundEventSet_CSoundEventSet_00c222d0.cpp"