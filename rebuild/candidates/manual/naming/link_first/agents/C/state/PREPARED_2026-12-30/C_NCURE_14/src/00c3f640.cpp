// CSalSwVoice::`scalar deleting destructor' -- slot 0 of the CSalSwVoice vftable 0x012B5CD0
// Leaf: ??_GCSalSwVoice@@UAEPAXI@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C3F640, 30 bytes, thiscall, ret 4:
//   push esi ; mov esi,ecx ; call ??1CSalSwVoice (0x00C3F620) ; test byte ptr [esp+8],1 ; je ; push esi ; call _CodaFree (0x00C3C370) ;
//   add esp,4 ; mov eax,esi ; pop esi ; ret 4
// Name: best-evidence, slot-position (SDK 2.10 fork; body differs). The compiler-generated deleting destructor of the class whose
//   vftable 0x012B5CD0 holds it in slot 0 (its only retail reference; ??0CSalSwVoice 0x00C3F600, the SDK-identical constructor,
//   stores that table). GameCODA SDK 2.10 SalPlatform.obj / SalSw3DVoice.obj carry ??_GCSalSwVoice@@UAEPAXI@Z with the destructor
//   chain inlined (no C++ EH there); retail calls the out-of-line implicit ??1CSalSwVoice. No PDB set names it. Was the stand-in free
//   function ?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z (NFB27 run u2a).
// A compiler-generated member has no source of its own: it is produced by the translation unit of ??0CSalSw2DVoice 0x00C3F760,
//   included below.
#include "../src/compiled/00/c3/CAIStateGroupBase_CAIStateGroupBase_00c3f760.cpp"
