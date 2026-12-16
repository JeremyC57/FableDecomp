// CGamePlayerInterface::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of CGamePlayerInterface's vftable 0x01231BDC
// Leaf: ??_GCGamePlayerInterface@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00449420, 30 bytes: call 0x00446BE0 (~CGamePlayerInterface), the flag test, operator delete, `ret 4`.
// Identity: retail RTTI places 0x00449420 in slot 0 of CGamePlayerInterface's vftable 0x01231BDC (rebuild/manifest/rtti-vtables.tsv). The body is
//   scalar (`test byte ptr [esp+8],1`), so the kind is ??_G (GOTCHAS NF424). PDB spellings: `??_GCGamePlayerInterface@@UAEPAXI@Z` in FableWin
//   (0x01A976A0); Ego_r names the same proc by its vftable-slot alias `??_ECGamePlayerInterface@@UAEPAXI@Z` (0x00444EC0), the landed ??_G / ??_E split.
// Unit: Ego_r (proc 124) and FableWin (proc 2) both list CGamePlayerInterface::`scalar deleting destructor' in game_player_interface.obj, the object
//   that also holds 0x004473A0's own function ??0CGamePlayerInterface@@QAE@ABVCMainGameComponent@@ABVCPlayerManager@@@Z.
// Option S thin row (owner ruling 2026-11-24; the rtti_conflict / RTTI deleting-destructor route, EXTRA_RULES 2026-12-15, K02): the landed
//   unit 0x004473A0 stores CGamePlayerInterface's vftable and emits this destructor as a pick-any COMDAT whose bytes and relocations equal
//   retail's here; it is included below with no code of its own, and compiled with that unit's catalog flags (none).
// Naming kit N1_B1 (PLAN3 E1, item B): was ?ScalarDeletingDestructor@CGamePlayerInterface@@QAEPAXI@Z calling the stand-in
//   ?Dtor@CGamePlayerInterface@@QAEXXZ; the row-local model is gone with it. The callee 0x00446BE0 now carries the PDB ??1CGamePlayerInterface@@UAE@XZ.
#include "../src/compiled/00/44/CGamePlayerInterface_CGamePlayerInterface_004473a0.cpp"
