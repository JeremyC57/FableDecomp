// EH unwind funclet @ 0x012172A8 of CCmdQueue::New (parent @ 0x00CAF680): VC7.1 emits the
// unwind funclets and the __ehhandler thunk of an EH-framed function as one block after the function;
// the linker placed Fable's blocks at 0x0121xxxx. This funclet is 11 bytes at +0x8 of the parent's
// block and is produced by the parent's translation unit, included below (no code of its own).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x012172A8, oracle length 11 bytes.
// Grade: landed -- byte-exact (the parent's object, funclet block offset 0x8) and the parent's
//        behaviour test PASS under the Linux lane (Wine + DDK 13.10.4035 cl.exe).
// Leaf: ?New@CCmdQueue@@UAEJPAPAVCDeferredCommand@@PAUIUnknown@@NPAU_GUID@@JFJPAUtagVARIANT@@3PAFH@Z
// Flags: /O2 /Oy /W3 /EHsc
#include "../src/compiled/00/ca/CEngineLandscapePatch_AllocateTask00caf680_00caf680.cpp"
