// EH unwind funclet @ 0x01217276 of CCmdQueue::~CCmdQueue (parent @ 0x00CAF580): VC7.1 emits the
// unwind funclets and the __ehhandler thunk of an EH-framed function as one block after the function;
// the linker placed Fable's blocks at 0x0121xxxx. This funclet is 11 bytes at +0x16 of the parent's
// block and is produced by the parent's translation unit, included below (no code of its own).
// Parent evidence: retail FuncInfo 0x01371A18 lists 0x01217276 in its unwind map; its __ehhandler thunk
// 0x0121728C (mov eax, FuncInfo) is pushed by the parent's EH prologue at 0x00CAF580.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x01217276, oracle length 11 bytes.
// Grade: landed -- byte-exact (the parent's object, funclet block offset 0x16) and the parent's
//        behaviour test PASS under the Linux lane (Wine + cl 13.10.3077).
// Leaf: ??1CCmdQueue@@UAE@XZ
// Flags: /O2 /Oy /W3 /EHsc
#include "../src/compiled/00/ca/CCmdQueue_CCmdQueue_00caf580.cpp"
