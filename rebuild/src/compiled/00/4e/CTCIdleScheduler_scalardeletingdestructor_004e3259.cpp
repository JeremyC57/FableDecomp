// CTCIdleScheduler::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor: the implicit
//   ~CTCIdleScheduler 0x004E3275, then operator delete when bit 0 of flags is set; returns this
// Leaf: ??_GCTCIdleScheduler@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E3259, 28 bytes, thiscall `ret 4`; slot 0 of the vftable 0x012426C4 (??_7CTCIdleScheduler@@6B@,
//   RTTI .?AVCTCIdleScheduler@@). Its only caller is that slot.
// Name: Ego_r.pdb 0x005033E7 (tc_register.obj) ??_GCTCIdleScheduler@@UAEPAXI@Z; the type records list __vecDelDtor (slot 0) as
//   compiler-generated (the ??_E vftable alias of this ??_G: no array new of CTCIdleScheduler). Was the made-up free function
//   ?CTCIdleScheduler_ScalarDeletingDestructor@@YIPAXPAXHI@Z calling the made-up ?CTCIdleScheduler_Destruct@@YIXPAX@Z (bound at 0x004E3275).
// Callees: ~CTCIdleScheduler 0x004E3275 (respelt in this run), operator delete 0x00BFE9BC.
// TU: emitted with the vtable by the ctor row 0x004E1537's translation unit, included below with no code of its own (thin row, as 0x00594CD2).
#include "../src/compiled/00/4e/CTCIdleScheduler_CTCIdleScheduler_004e1537.cpp"
