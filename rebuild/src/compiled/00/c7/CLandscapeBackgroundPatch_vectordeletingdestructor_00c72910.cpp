// CSalOpenALVoice::`scalar deleting destructor' -- slot 0 of the CSalOpenALVoice vftable 0x012BEE40
// Leaf: ??_GCSalOpenALVoice@@UAEPAXI@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C72910, 30 bytes, thiscall, ret 4:
//   push esi ; mov esi,ecx ; call ??1CSalOpenALVoice (0x00C564B0) ; test byte ptr [esp+8],1 ; je ; push esi ; call _CodaFree (0x00C3C370) ;
//   add esp,4 ; mov eax,esi ; pop esi ; ret 4
// Name: best-evidence, slot-position (SDK 2.10 fork; body differs). The compiler-generated deleting destructor of the class whose
//   vftable 0x012BEE40 holds it in slot 0 (its only retail reference; ??0CSalOpenALVoice 0x00C72600 stores that table). The SDK
//   SalOpenALVoice.obj carries ??_GCSalOpenALVoice@@UAEPAXI@Z with the destructor chain inlined (no C++ EH there). No PDB set names
//   it. Was the stand-in ?VecDel@T@@QAEPAXI@Z (NFB27 run oal).
// A compiler-generated member has no source of its own: it is produced by the translation unit of ??0CSalOpenALVoice 0x00C72600,
//   included below.
#include "../src/compiled/00/c7/C3DAnimationUtil_C3DAnimationUtil_00c72600.cpp"
