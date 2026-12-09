// CSalBaseVoice::`scalar deleting destructor' -- slot 0 of the CSalBaseVoice vftable 0x012B5C10
// Leaf: ??_GCSalBaseVoice@@UAEPAXI@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C3F470, 30 bytes, thiscall, ret 4:
//   push esi ; mov esi,ecx ; call ??1CSalBaseVoice (0x00C3F3D0) ; test byte ptr [esp+8],1 ; je ; push esi ; call _CodaFree (0x00C3C370) ;
//   add esp,4 ; mov eax,esi ; pop esi ; ret 4
// Name: best-evidence, slot-position (SDK 2.10 fork; body differs). The compiler-generated deleting destructor of the class whose
//   vftable 0x012B5C10 holds it in slot 0 (its only retail reference). GameCODA SDK 2.10 CODAApi.lib Release SalBaseVoice.obj carries
//   ??_GCSalBaseVoice@@UAEPAXI@Z, but as a 57-byte body with the destructor inlined (no C++ EH there); retail calls the out-of-line
//   destructor. No PDB set names it. Was the stand-in free function
//   ?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z (catalog CVtable_012b5c10::vfunc_0).
// A compiler-generated member has no source of its own: it is produced by the translation unit of ??1CSalBaseVoice 0x00C3F3D0,
//   included below.
#include "../src/compiled/00/c3/CVtable012B5C10_CVtable012B5C10_00c3f3d0.cpp"
