// EH unwind funclet @ 0x01215220 of CSalSw2DVoice::CSalSw2DVoice (parent @ 0x00C3F760): VC7.1 emits the
// unwind funclets and the __ehhandler thunk of an EH-framed function as one block after the function;
// the linker placed Fable's blocks at 0x0121xxxx. This funclet is 8 bytes at +0x0 of the parent's
// block and is produced by the parent's translation unit, included below (no code of its own). It destroys the CSalSwVoice part of the voice under construction (0x00C3F620).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x01215220, oracle length 8 bytes.
// mov ecx,[ebp-10h] ; jmp ??1CSalSwVoice@@UAE@XZ (0x00C3F620), the base-subobject cleanup (EH state 0).
// Parent self (NFB27 run u2a): ??0CSalSw2DVoice@@QAE@XZ (was ??0CAIStateGroupBase@@QAE@XZ).
// Grade: landed -- byte-exact (the parent's object, funclet block offset 0x0) and the parent's
//        behaviour test PASS under the Linux lane (Wine + DDK 13.10.4035 cl.exe).
// Flags: /O2 /Oy /W3 /EHsc
#include "../src/compiled/00/c3/CAIStateGroupBase_CAIStateGroupBase_00c3f760.cpp"