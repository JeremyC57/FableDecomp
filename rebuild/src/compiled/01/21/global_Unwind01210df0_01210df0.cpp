// EH unwind funclet @ 0x01210DF0 of CAudioParamBlock::~CAudioParamBlock (parent @ 0x00C0A9A0): VC7.1 emits the
// unwind funclets and the __ehhandler thunk of an EH-framed function as one block after the function;
// the linker placed Fable's blocks at 0x0121xxxx. This funclet is 24 bytes at +0x0 of the parent's
// block and is produced by the parent's translation unit, included below (no code of its own). It destroys the 16 names of the gain faders at +0x364 (0x00C0BA40, through the array iterator 0x00BFEED8).
// Parent evidence: retail FuncInfo 0x01369A6C lists 0x01210DF0 in its unwind map; its __ehhandler thunk
// 0x01210E08 (mov eax, FuncInfo) is pushed by the parent's EH prologue at 0x00C0A9A0.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x01210DF0, oracle length 24 bytes.
// Grade: landed -- byte-exact (the parent's object, funclet block offset 0x0) and the parent's
//        behaviour test PASS under the Linux lane (Wine + cl 13.10.3077).
// Flags: /O2 /Oy /W3 /EHsc
#include "../src/compiled/00/c0/CAudioParamBlock_CAudioParamBlock_00c0a9a0.cpp"