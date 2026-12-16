// CStartupDefinitionManager::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of CStartupDefinitionManager's vftable 0x0123117C
// Leaf: ??_GCStartupDefinitionManager@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00433D19, 26 bytes (`call 0x009B02E0` ~CDefinitionManager, `pop ecx` after operator delete: a size TU).
// Identity: the ctor 0x00433693 stores vftable 0x0123117C, whose slot 0 is 0x00433D19. The body is scalar (`test byte ptr [esp+8],1`), so the
//   kind is ??_G. PDB spellings: `??_GCStartupDefinitionManager@@UAEPAXI@Z` in Ego_r (0x0044207F); `??_ECStartupDefinitionManager@@UAEPAXI@Z`
//   (the vftable-slot alias) in FableWin (0x01B315BD).
// Unit: Ego_r (proc 10) and FableWin (proc 4) both list CStartupDefinitionManager::`scalar deleting destructor' in startup_definition_manager.obj,
//   the object that also holds the ctor 0x00433693 (Ego_r proc 4, FableWin proc 3). ~CStartupDefinitionManager is compiler-generated (no Ego_r
//   proc; inlined here), so the deleting destructor calls ~CDefinitionManager directly.
// Option S thin row (owner ruling 2026-11-24; the RTTI deleting-destructor route, EXTRA_RULES 2026-12-15, K02): the landed unit 0x00433693, with
//   its destructor now implicit (P4A_E1R1), emits this destructor as a pick-any COMDAT whose bytes and relocations equal retail's here; it is
//   included below with no code of its own, and compiled with that unit's catalog flags (none; the unit sets #pragma optimize("s", on)).
// Naming kit P4A_E1R1 (PLAN3 E1, ruling B2-R1): was ?ScalarDeletingDestructor@CStartupDefinitionManager@@QAEPAXI@Z, a stand-in model calling
//   the stand-in ?Dtor@CStartupDefinitionManager@@QAEXXZ at 0x009B02E0; the row-local model is gone with it.
#include "../src/compiled/00/43/CStartupDefinitionManager_CStartupDefinitionManager_00433693.cpp"
