// EH unwind funclet @ 0x012157F0 of PKCMailbox<SDecoderMessage>::PKCMailbox (parent @ 0x00C48800): VC7.1 emits the
// unwind funclets and the __ehhandler thunk of an EH-framed function as one block after the function;
// the linker placed Fable's blocks at 0x0121xxxx. This funclet is 8 bytes at +0x0 of the parent's
// block and is produced by the parent's translation unit, included below (no code of its own).
// Leaf: ??0?$PKCMailbox@USDecoderMessage@@@@QAE@PAV?$PKCQueue@USDecoderMessage@@@@J@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x012157F0, oracle length 8 bytes.
// Grade: landed -- byte-exact (the parent's object, funclet block offset 0x0) and the parent's
//        behaviour test PASS under the Linux lane (Wine + DDK 13.10.4035 cl.exe).
#include "../src/compiled/00/c4/unattributed_CScriptEntry00c48800_00c48800.cpp"
