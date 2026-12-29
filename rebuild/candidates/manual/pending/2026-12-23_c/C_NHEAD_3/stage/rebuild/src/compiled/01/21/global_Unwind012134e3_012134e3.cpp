// EH unwind funclet @ 0x012134E3 of PKCHandleBasedMemoryPool::PKCHandleBasedMemoryPool (parent @ 0x00C28AE0): VC7.1 emits the
// unwind funclets and the __ehhandler thunk of an EH-framed function as one block after the function;
// the linker placed Fable's blocks at 0x0121xxxx. This funclet is 11 bytes at +0x0 of the parent's
// block and is produced by the parent's translation unit, included below (no code of its own).
// Parent evidence: retail FuncInfo 0x0136CED0 lists 0x012134E3 in its unwind map; its __ehhandler thunk
// 0x012134EE (mov eax, FuncInfo) is pushed by the parent's EH prologue at 0x00C28AE0.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x012134E3, oracle length 11 bytes.
// Grade: landed -- byte-exact (the parent's object, funclet block offset 0x0) and the parent's
//        behaviour test PASS under the Linux lane (Wine + cl 13.10.3077).
// Leaf: ??0PKCHandleBasedMemoryPool@@QAE@XZ
// Flags: /O2 /Oy /W3 /EHsc
#include "../src/compiled/00/c2/PKCHandleBasedMemoryPool_PKCHandleBasedMemoryPool_00c28ae0.cpp"
