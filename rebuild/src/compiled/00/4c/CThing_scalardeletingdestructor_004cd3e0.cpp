// CThing::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor: ~CThing, then the global operator
//   delete when bit 0 of flags is set; returns this
// Leaf: ??_GCThing@@MAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004CD3E0, 28 bytes, thiscall, `ret 4`; vftable ??_7CThing 0x01239ABC slot 0. Ego_r.pdb 0x004CE320 +
//   FableWin.pdb 0x01CEE540 name ??_GCThing@@MAEPAXI@Z (protected, as ~CThing is), Ego_d.pdb ??_ECThing@@MAEPAXI@Z (VC7.1's weak alias).
//   Body: `push esi ; mov esi,ecx ; call ??1CThing@@MAE@XZ 0x004C8310 ; test [esp+8],1 ; je ; push esi ; call 0x00BFEB1C ; add esp,4 ;
//   mov eax,esi ; pop esi ; ret 4`: the cdecl global delete, because the constructor's TU does not see CThing's class operator delete.
// Agent BEH23 (2026-12-06, the 0x004C9030 unit; T3 nf310's 0x004CD3E0 binder): was ?CThing_scalar_deleting_destructor@@YIPAXPAVCThing@@HI@Z
//   (a made-up fastcall free function; it bound the stand-in ?CThing_dtor@@YIXPAVCThing@@@Z). VC7.1 emits the ??_G as a pick-any COMDAT
//   beside the vtable, only in a TU whose code stores the vptr: retail's is the constructor 0x004C9030, so this function is produced by that
//   translation unit, included below with no code of its own (the 0x005297D0 / 0x00529A40 thin-row pattern).
#include "../src/compiled/00/4c/CThing_CThing_004c9030.cpp"
