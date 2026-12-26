// EH unwind funclet @ 0x01214AAA of CInstance::Update (parent @ 0x00C38D60): VC7.1 emits the
// unwind funclets and the __ehhandler thunk of an EH-framed function as one block after the function;
// the linker placed Fable's blocks at 0x0121xxxx. This funclet is 11 bytes at +0x0 of the parent's
// block and is produced by the parent's translation unit, included below (no code of its own). It frees the memory of the CCodaFrameStreamer whose constructor was left by an exception (operator delete 0x00BFE9BC).
// Parent evidence: retail FuncInfo 0x0136EBA0 lists 0x01214AAA in its unwind map; its __ehhandler thunk
// 0x01214AC5 (mov eax, FuncInfo) is pushed by the parent's EH prologue at 0x00C38D60.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x01214AAA, oracle length 11 bytes.
// Grade: landed -- byte-exact (the parent's object, funclet block offset 0x0) and the parent's
//        behaviour test PASS under the Linux lane (Wine + cl 13.10.3077).
// Flags: /O2 /Oy /W3 /EHsc
#include "../src/compiled/00/c3/CInstance_Update_00c38d60.cpp"