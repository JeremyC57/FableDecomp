// CThingGameObject::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor: ~CThingGameObject, then
//   the CThing class operator delete when bit 0 of flags is set; returns this
// Leaf: ??_GCThingGameObject@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005298C0, 28 bytes, thiscall, `ret 4`; vftable 0x01244F7C slot 0 (VC7.1 emits ??_E as a weak alias
//   of this ??_G when the class has no operator delete[]). Body: `push esi ; mov esi,ecx ; call ??1CThingGameObject@@UAE@XZ 0x00838A00 ;
//   test [esp+8],1 ; je ; mov ecx,esi ; call ??3CThing@@KIXPAX@Z 0x004C73B0 ; mov eax,esi ; pop esi ; ret 4`.
// Agent BEH21 (2026-12-06, PRIORITY beh21, with T3 nf374's port 0x005299C0): was ?ScalarDeletingDestructor@CThingGameObject@@QAEPAXI@Z (a
//   made-up member over a local model; its calls bound made-up Destroy / FreeSelf spellings). VC7.1 emits the ??_G as a pick-any COMDAT
//   beside the vtable, only in a TU whose code stores the vptr. CThingGameObject has no out-of-line constructor; retail's copy sits in the
//   CThingVillage TU (0x005298C0 .. 0x00529A40, its ctor 0x005299C0 inlines CThingGameObject's), so this function is produced by that
//   translation unit, included below with no code of its own (the Option S thin-row pattern, NF422 ctor-owned units; rsPC's 0x005297D0).
//   ~CThingGameObject is Ego_r.pdb + FableWin.pdb ??1CThingGameObject@@UAE@XZ (engine/CThingGameObject.h _OVERRIDES).
#include "../src/compiled/00/52/CThingVillage_CThingVillage_005299c0.cpp"
