// CIdleSchedulerDef::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor with the implicit
//   ~CIdleSchedulerDef inlined: Period's tree (+0x3C) destroyed out of line, then ~CParentDefClassBase, then operator delete when bit 0 of
//   flags is set; returns this
// Leaf: ??_GCIdleSchedulerDef@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E3F3F, 38 bytes, thiscall `ret 4`; slot 0 of the CIdleSchedulerDef vftable 0x01243124 (RTTI
//   .?AVCIdleSchedulerDef@@ : CParentDefClassBase).
// Name: the VC7.1 scalar deleting destructor of CIdleSchedulerDef (Ego_r.pdb / FableWin.pdb name the vftable slot ??_ECIdleSchedulerDef,
//   the weak alias of this ??_G in the emitting object). Was the made-up free function
//   ?CIdleSchedulerDef_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z, which bound the tree destructor 0x004DD52B as the made-up
//   ?DestructMember_004dd52b@@YIXPAX@Z.
// Callees: ~_Rb_tree<EIdleStateGroup,pair<const EIdleStateGroup,long>,...> 0x004DD52B (respelt in agent DEF59 run cb; Ego_r.pdb
//   CIdleSchedulerDef::Period map<EIdleStateGroup,long>, retail +0x3C), ~CParentDefClassBase 0x00430300, operator delete 0x00BFE9BC.
// TU: VC7.1 emits ??_GCIdleSchedulerDef@@UAEPAXI@Z with the vtable in the TU that defines the constructor; the landed ctor row 0x004E3F21
//   (CIdleSchedulerDef declared there) is that TU and its ??_G is retail's 38 bytes, so this is a thin row of that file, included below with
//   no code of its own (the 0x00594CD2 pattern).
#include "../src/compiled/00/4e/CIdleSchedulerDef_CIdleSchedulerDef_004e3f21.cpp"
