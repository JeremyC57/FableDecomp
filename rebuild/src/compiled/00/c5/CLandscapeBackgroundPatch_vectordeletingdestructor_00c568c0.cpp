// CSalOpenAL3DVoice::`scalar deleting destructor' -- slot 0 of the CSalOpenAL3DVoice vftable 0x012B8CC8
// Leaf: ??_GCSalOpenAL3DVoice@@UAEPAXI@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C568C0, 30 bytes, thiscall, ret 4:
//   push esi ; mov esi,ecx ; call ??1CSalOpenAL3DVoice (0x00C568E0) ; test byte ptr [esp+8],1 ; je ; push esi ; call _CodaFree (0x00C3C370) ;
//   add esp,4 ; mov eax,esi ; pop esi ; ret 4
// Name: best-evidence, slot-position (SDK 2.10 fork; body differs). The compiler-generated deleting destructor of the class whose
//   vftable 0x012B8CC8 holds it in slot 0 (its only retail reference). SDK 2.10 SalOpenAL.obj carries ??_GCSalOpenAL3DVoice@@UAEPAXI@Z
//   with the same 11 instructions, but its call goes to the shared ??1CSalOpenALVoice COMDAT (no C++ EH there); retail calls the
//   class's own implicit destructor 0x00C568E0 (0x00C568C3). No PDB set names it. Was a stand-in free function (NFB28 run oal23).
// A compiler-generated member has no source of its own: it is produced by the translation unit of ?Create3DVoice@CSalOpenAL 0x00C56860
//   (which holds the class's only `new`), included below.
#include "../src/compiled/00/c5/global_Create00c56860_00c56860.cpp"
