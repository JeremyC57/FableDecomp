// EH unwind funclet @ 0x012139EB of CSoundAtmos::CSoundAtmos (parent @ 0x00C2CBD0): VC7.1 emits the
// unwind funclets and the __ehhandler thunk of an EH-framed function as one block after the function;
// the linker placed Fable's blocks at 0x0121xxxx. This funclet is 11 bytes at +0x10 of the parent's
// block and is produced by the parent's translation unit, included below (no code of its own): it runs
// the destructor of the channel list (this+0x08; ~CSoundAtmosChannelList 0x00C2D030), EH state 2.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x012139EB, oracle length 11 bytes.
// Grade: RELOCATION_MATCH -- byte-exact (the parent's object, funclet block offset 0x10) with the parent's behaviour test.
// Leaf: ??0CSoundAtmos@@QAE@PAVPKCDeferredBank@@@Z
// Flags: /EHsc
#include "../src/compiled/00/c2/CEventScript_CEventScript_00c2cbd0.cpp"