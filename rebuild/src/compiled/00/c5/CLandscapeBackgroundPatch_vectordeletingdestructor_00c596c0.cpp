// CSalVoice::`scalar deleting destructor' -- slot 0 of the CSalVoice vftable 0x012B8F78
// Leaf: ??_GCSalVoice@@UAEPAXI@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C596C0, 30 bytes, thiscall, ret 4:
//   push esi ; mov esi,ecx ; call ??1CSalVoice (0x00C3E4B0) ; test byte ptr [esp+8],1 ; je ; push esi ; call _CodaFree (0x00C3C370) ;
//   add esp,4 ; mov eax,esi ; pop esi ; ret 4
// Name: best-evidence, one-source:gamecoda-sdk (run nfb25 salvoice). The compiler-generated deleting destructor of CSalVoice; GameCODA
//   SDK 2.10 CODAApi.lib Release SalBaseVoice.obj carries the COMDAT ??_GCSalVoice@@UAEPAXI@Z. Its only retail reference is slot 0 of
//   0x012B8F78. No PDB set names it.
// A compiler-generated member has no source of its own: it is produced by the translation unit of ??0CSalBaseVoice 0x00C59BA0
//   (R-NFB25-3), included below.
#include "../src/compiled/00/c5/CCodaVoice_CCodaVoice_00c59ba0.cpp"
