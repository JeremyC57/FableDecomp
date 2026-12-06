// CThingPhysical::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor: ~CThingPhysical, then the
//   CThing class operator delete when bit 0 of flags is set; returns this
// Leaf: ??_GCThingPhysical@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005297D0, 28 bytes, thiscall, `ret 4`; vftable 0x01244E84 slot 0 (Ego_r.pdb 0x005326A0 + FableWin.pdb
//   0x01D3ED60 name it ??_ECThingPhysical@@UAEPAXI@Z: VC7.1 emits ??_E as a weak alias of this ??_G when the class has no operator delete[]).
//   Body: `push esi ; mov esi,ecx ; call ??1CThingPhysical@@UAE@XZ 0x006A5D50 ; test [esp+8],1 ; je ; mov ecx,esi ;
//   call ??3CThing@@KIXPAX@Z 0x004C73B0 ; mov eax,esi ; pop esi ; ret 4`.
// Agent BEH20 (2026-12-06, PRIORITY beh20, the CThingPhysical cascade C): was ?ScalarDeletingDestructor@CThingPhysical@@QAEPAXI@Z (a made-up
//   member over a local model; its operator delete call bound the made-up ?FreeSelf@CThingPhysical@@QAEXXZ). VC7.1 emits the ??_G as a
//   pick-any COMDAT beside the vtable, only in a TU whose code stores the vptr: retail's is the constructor 0x005296B0, so this function
//   is produced by that translation unit, included below with no code of its own (the nf251 0x00B2AB10 / Option S thin-row pattern,
//   NF422 ctor-owned units).
#include "../src/compiled/00/52/CThingPhysical_CThingPhysical_005296b0.cpp"
