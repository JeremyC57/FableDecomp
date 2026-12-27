// EH unwind funclet @ 0x012139E3 of CSoundAtmos::CSoundAtmos (parent @ 0x00C2CBD0): VC7.1 emits the
// unwind funclets and the __ehhandler thunk of an EH-framed function as one block after the function;
// the linker placed Fable's blocks at 0x0121xxxx. This funclet is 8 bytes at +0x8 of the parent's
// block and is produced by the parent's translation unit, included below (no code of its own): it runs
// the channel list's PKCTRUnkeyedList<CSoundAtmosChannel> base destructor (the container `this` homed in the dead argument slot [ebp+4]; 0x00C2CD90), EH state 1.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x012139E3, oracle length 8 bytes.
// Grade: RELOCATION_MATCH -- byte-exact (the parent's object, funclet block offset 0x8) with the parent's behaviour test.
// Leaf: ??0CSoundAtmos@@QAE@PAVPKCDeferredBank@@@Z
// Flags: /EHsc
#include "../src/compiled/00/c2/CEventScript_CEventScript_00c2cbd0.cpp"