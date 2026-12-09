// CSalVoice::`scalar deleting destructor' -- slot 0 of the CSalVoice vftable 0x012B8F78
// Leaf: ??_GCSalVoice@@UAEPAXI@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C596C0, 30 bytes, thiscall, ret 4:
//   push esi ; mov esi,ecx ; call ??1CSalVoice (0x00C3E4B0) ; test byte ptr [esp+8],1 ; je ; push esi ; call _CodaFree (0x00C3C370) ;
//   add esp,4 ; mov eax,esi ; pop esi ; ret 4
// Name: best-evidence, one-source:gamecoda-sdk. The compiler-generated deleting destructor of CSalVoice (implicit destructor; the inline
//   CCodaObjectBase::operator delete frees through _CodaFree). GameCODA SDK 2.10 CODAApi.lib Release SalBaseVoice.obj carries the COMDAT
//   ??_GCSalVoice@@UAEPAXI@Z. Its only retail reference is slot 0 of 0x012B8F78. No PDB set names it. Was the stand-in free function
//   ?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z (catalog CVtable_012b8f78::vfunc_0).
// A compiler-generated member has no source of its own: it is produced by the translation unit of ??0CSalVoice 0x00C596A0, included below.
#include "../src/compiled/00/c5/C3DAnimationUtil_C3DAnimationUtil_00c596a0.cpp"
