// EH unwind funclet @ 0x012137FF of CDispatcherB_00c2c7e0::Register (parent @ 0x00C2BCF0): VC7.1 emits the
// unwind funclets and the __ehhandler thunk of an EH-framed function as one block after the function;
// the linker placed Fable's blocks at 0x0121xxxx. This funclet is 8 bytes at +0x0 of the parent's
// block and is produced by the parent's translation unit, included below (no code of its own). It destroys the local CEmitterCreateEntryVisitor (0x00C2BF30).
// Parent evidence: retail FuncInfo 0x0136D2E8 lists 0x012137FF in its unwind map; its __ehhandler thunk
// 0x01213807 (mov eax, FuncInfo) is pushed by the parent's EH prologue at 0x00C2BCF0.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x012137FF, oracle length 8 bytes.
// Grade: landed -- byte-exact (the parent's object, funclet block offset 0x0) and the parent's
//        behaviour test PASS under the Linux lane (Wine + cl 13.10.3077).
// Flags: /O2 /Oy /W3 /EHsc
#include "../src/compiled/00/c2/CDispatcherB00c2c7e0_Register_00c2bcf0.cpp"