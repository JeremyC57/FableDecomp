// CSalSwBaseVoice::`scalar deleting destructor' -- slot 0 of the CSalSwBaseVoice vftable 0x012B5C60
// Leaf: ??_GCSalSwBaseVoice@@UAEPAXI@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C3F5A0, 30 bytes, thiscall, ret 4:
//   push esi ; mov esi,ecx ; call ??1CSalSwBaseVoice (0x00C3F490) ; test byte ptr [esp+8],1 ; je ; push esi ; call _CodaFree
//   (0x00C3C370) ; add esp,4 ; mov eax,esi ; pop esi ; ret 4
// Name: best-evidence, slot-position (SDK 2.10 fork; body differs). The compiler-generated deleting destructor of the class whose
//   vftable 0x012B5C60 holds it in slot 0 (its only retail reference). GameCODA SDK 2.10 CODAApi.lib Release SalPlatform.obj carries
//   ??_GCSalSwBaseVoice@@UAEPAXI@Z, but as a 91-byte body with the destructor inlined (no C++ EH there). No PDB set names it. Was the
//   stand-in ?VecDel@T@@QAEPAXI@Z (catalog CVtable_012b5c60::vfunc_0).
// A compiler-generated member has no source of its own: it is produced by the translation unit of ??1CSalSwBaseVoice 0x00C3F490,
//   included below.
#include "../src/compiled/00/c3/CVtable012b5c60_CVtable012b5c60_00c3f490.cpp"
