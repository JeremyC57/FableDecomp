// CSalSwBuffer::`scalar deleting destructor' -- slot 0 of the CSalSwBuffer vftable 0x012B8FC4
// Leaf: ??_GCSalSwBuffer@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C5D0C0, 30 bytes, thiscall, ret 4:
//   push esi ; mov esi,ecx ; call ??1CSalSwBuffer (0x00C3E4C0) ; test byte ptr [esp+8],1 ; je ; push esi ; call _CodaFree (0x00C3C370) ;
//   add esp,4 ; mov eax,esi ; pop esi ; ret 4
// Name: best-evidence, slot-position (SDK 2.10 fork; body differs). The compiler-generated deleting destructor of the class whose
//   vftable 0x012B8FC4 holds it in slot 0 (its only retail reference; ??0CSalSwBuffer 0x00C5D0A0, the SDK-identical constructor,
//   stores that table). GameCODA SDK 2.10 carries ??_GCSalSwBuffer@@UAEPAXI@Z with the inline destructor expanded; retail calls the
//   kept out-of-line copy 0x00C3E4C0 (R-NFB19-2). No PDB set names it. Was the stand-in ?VecDel@T@@QAEPAXI@Z (NFB27 run u2a).
// A compiler-generated member has no source of its own: it is produced by the translation unit of ??0CSalSwBuffer 0x00C5D0A0,
//   included below.
#include "../src/compiled/00/c5/CAudioRingBuffer_CAudioRingBuffer_00c5d0a0.cpp"
