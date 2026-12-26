// EH unwind funclet @ 0x012139F6 of CSoundAtmos::CSoundAtmos (parent @ 0x00C2CBD0): VC7.1 emits the
// unwind funclets and the __ehhandler thunk of an EH-framed function as one block after the function;
// the linker placed Fable's blocks at 0x0121xxxx. This funclet is 11 bytes at +0x1b of the parent's
// block and is produced by the parent's translation unit, included below (no code of its own): it runs
// the flag override destructor (this+0x38; ~CFlagOverride 0x00C147D0), EH state 3.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x012139F6, oracle length 11 bytes.
// Grade: RELOCATION_MATCH -- byte-exact (the parent's object, funclet block offset 0x1b) with the parent's behaviour test.
// Leaf: ??0CSoundAtmos@@QAE@PAVPKCDeferredBank@@@Z
// Flags: /EHsc
#include "../src/compiled/00/c2/CEventScript_CEventScript_00c2cbd0.cpp"