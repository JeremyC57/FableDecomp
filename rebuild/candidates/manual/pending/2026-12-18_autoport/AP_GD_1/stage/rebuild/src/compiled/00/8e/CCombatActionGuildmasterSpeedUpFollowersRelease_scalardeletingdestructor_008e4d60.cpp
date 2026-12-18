// CCombatAction_Guildmaster_SpeedUpFollowersRelease::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor: CCombatActionBase::~CCombatActionBase() 0x0062E900, then operator delete
//   when bit 0 of flags is set; returns this
// Leaf: ??_GCCombatAction_Guildmaster_SpeedUpFollowersRelease@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x008E4D60, 30 bytes, thiscall, `ret 4`; vftable 0x01286C4C slot 0 (rebuild/manifest/rtti-vtables.tsv; RTTI .?AVCCombatAction_Guildmaster_SpeedUpFollowersRelease@@).
// Identity: slot 0 of the class's retail vftable; ??_G is VC7.1's scalar deleting destructor (no vector form in retail, GOTCHAS NF424).
//   fablewin_pdb_names lists it (one PDB name set, used as proven, owner 2026-11-30).
//   Was ?CCombatAction_Guildmaster_SpeedUpFollowersRelease_scalar_deleting_destructor@@YIPAXPAVCCombatAction_Guildmaster_SpeedUpFollowersRelease@@HI@Z (a made-up stand-in).
// TU: VC7.1 emits ??_GCCombatAction_Guildmaster_SpeedUpFollowersRelease@@UAEPAXI@Z as a pick-any COMDAT beside the vtable, only in a TU whose code stores the vptr or
//   destroys the class: the landed row 0x008E50D0 (CCombatActionGuildmasterSpeedUpFollowersRelease_Clone_008e50d0.cpp), included below with no code of its own (the 0x008E3700 / 0x00741370
//   precedent). Option S: one retail compiland.
#include "../src/compiled/00/8e/CCombatActionGuildmasterSpeedUpFollowersRelease_Clone_008e50d0.cpp"
