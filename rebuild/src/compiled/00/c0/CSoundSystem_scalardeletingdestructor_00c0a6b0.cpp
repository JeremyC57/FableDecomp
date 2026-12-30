// CSoundSystem::`scalar deleting destructor'(unsigned int flags) -- run ~CSoundSystem (0x00C09380), free the object when bit 0 of the flags is set, return it
// Leaf: ??_GCSoundSystem@@UAEPAXI@Z
// Naming (naming wave 21, DECISIONS_W20_RESOLVED): CAudioOwner -> CSoundSystem, the one class name for vtable 0x012B1E24 (the libpk sound system CreateSoundSystem_00c096e0 0x00C096E0 returns and the landed CSoundManagerLH ctor 0x00A3EF00 drives; descriptive, libpk has no PDB).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C0A6B0, 30 bytes: `push esi ; mov esi,ecx ; call 0x00C09380 ; test byte [esp+8],1 ;
//   je ; push esi ; call operator delete 0x00BFE9BC ; add esp,4 ; mov eax,esi ; pop esi ; ret 4`.
// Naming (sweep1, 2026-10-25): was landed as CVtable_012b1e24 / a global `__fastcall`
//   CLandscapeBackgroundPatch_vector_deleting_destructor(self, edx_unused, flags) stand-in (the manifest's
//   CLandscapeBackgroundPatch::`vector deleting destructor' is propagated); descriptive (no PDB covers this library).
//   It is slot 14 of vtable 0x012B1E24 (xref .rdata 0x012B1E5C), the vtable stored only by the audio owner's
//   constructor 0x00C094A0 and destructor 0x00C09380 (chunk 431's CSoundSystem, renamed this pass); slot 0 is the owner's
//   pump 0x00C09270, and the interface base vtable 0x012B1A64 has `_purecall` in slots 0-13 and its own deleting
//   destructor 0x00C09780 in slot 14.
// Shape: a thin row of the constructor 0x00C094A0, which stores the class table 0x012B1E24: its object holds this function with the other slots' real names.
// Flags: /EHsc
#include "../src/compiled/00/c0/CSoundSystem_CSoundSystem_00c094a0.cpp"
