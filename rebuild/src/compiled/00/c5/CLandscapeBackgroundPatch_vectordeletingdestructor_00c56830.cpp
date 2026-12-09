// CSalOpenAL2DVoice::`scalar deleting destructor' -- slot 0 of the CSalOpenAL2DVoice vftable 0x012B8D48
// Leaf: ??_GCSalOpenAL2DVoice@@UAEPAXI@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C56830, 30 bytes, thiscall, ret 4:
//   push esi ; mov esi,ecx ; call ??1CSalOpenAL2DVoice (0x00C56850) ; test byte ptr [esp+8],1 ; je ; push esi ; call _CodaFree (0x00C3C370) ;
//   add esp,4 ; mov eax,esi ; pop esi ; ret 4
// Name: best-evidence, slot-position (SDK 2.10 fork; body differs). The compiler-generated deleting destructor of the class whose
//   vftable 0x012B8D48 holds it in slot 0 (its only retail reference). SDK 2.10 SalOpenAL.obj carries ??_GCSalOpenAL2DVoice@@UAEPAXI@Z
//   with the same 11 instructions, but its call goes to the shared ??1CSalOpenALVoice COMDAT (no C++ EH there); retail calls the
//   class's own implicit destructor 0x00C56850 (0x00C56833). No PDB set names it. Was a stand-in free function (NFB28 run oal23).
// A compiler-generated member has no source of its own: it is produced by the translation unit of ?Create2DVoice@CSalOpenAL 0x00C56CD0
//   (which holds the class's only `new`), included below.
#include "../src/compiled/00/c5/global_Create00c56cd0_00c56cd0.cpp"
