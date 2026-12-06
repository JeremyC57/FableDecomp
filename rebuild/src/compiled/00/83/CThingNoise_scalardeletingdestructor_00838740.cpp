// CThingNoise::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor: the implicit ~CThingNoise (that
//   is ~CThing), then the CThing class operator delete when bit 0 of flags is set; returns this
// Leaf: ??_GCThingNoise@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00838740, 28 bytes, thiscall, `ret 4`; vftable ??_7CThingNoise 0x01272EE4 slot 0 (Ego_r.pdb 0x0082C540
//   names it ??_ECThingNoise@@UAEPAXI@Z: VC7.1 emits ??_E as a weak alias of this ??_G when the class has no operator delete[]).
//   Body: `push esi ; mov esi,ecx ; call ??1CThing@@MAE@XZ 0x004C8310 ; test [esp+8],1 ; je ; mov ecx,esi ;
//   call ??3CThing@@KIXPAX@Z 0x004C73B0 ; mov eax,esi ; pop esi ; ret 4`.
// Agent BEH23 (2026-12-06, the 0x004C9030 unit; T3 nf310's 0x00838740 binder): was ?ScalarDeletingDestructor@CThingNoise@@QAEPAXI@Z (a
//   made-up member over a local model; it bound the stand-ins ?Destroy@CThingNoise@@QAEXXZ and ?FreeSelf@CThingNoise@@QAEXXZ). VC7.1 emits the
//   ??_G as a pick-any COMDAT beside the vtable, only in a TU whose code stores the vptr: retail's is the constructor 0x00838530, so this
//   function is produced by that translation unit, included below with no code of its own (the 0x005297D0 / 0x00529A40 thin-row pattern).
#include "../src/compiled/00/83/CThingNoise_CThingNoise_00838530.cpp"
