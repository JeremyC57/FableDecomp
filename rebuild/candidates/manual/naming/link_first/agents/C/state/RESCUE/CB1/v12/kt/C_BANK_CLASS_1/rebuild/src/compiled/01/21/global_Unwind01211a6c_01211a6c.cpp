// EH unwind funclet @ 0x01211A6C of PKCDeferredBank::~PKCDeferredBank (parent @ 0x00C14F90): VC7.1 emits the
// unwind funclets and the __ehhandler thunk of an EH-framed function as one block after the function;
// the linker placed Fable's blocks at 0x0121xxxx. This funclet is 8 bytes at +0x0 of the parent's
// block and is produced by the parent's translation unit, included below (no code of its own). It destroys the LHA::CAtmosSystem at +0x00 (0x00C14770).
// Parent evidence: retail FuncInfo 0x0136AD3C lists 0x01211A6C in its unwind map; its __ehhandler thunk
// 0x01211AC1 (mov eax, FuncInfo) is pushed by the parent's EH prologue at 0x00C14F90.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x01211A6C, oracle length 8 bytes.
// Grade: landed -- byte-exact (the parent's object, funclet block offset 0x0) and the parent's
//        behaviour test PASS under the Linux lane (Wine + cl 13.10.3077).
// Leaf: ??1PKCDeferredBank@@UAE@XZ
// Flags: /O2 /Oy /W3 /EHsc
#include "../src/compiled/00/c1/PKCDeferredBank_PKCDeferredBank_00c14f90.cpp"