// NScript::CQ_ArenaHoldingScriptScript::CEntranceGuard::Alloc(CQ_ArenaHoldingScriptScript& parent, CScriptDataBase* data, const CScriptThing& me) -- entity-script factory of the "EntranceGuard" binding: new CEntranceGuard(parent, data, me) (CEntityScriptBase(*parent.Game, me), ParentClass = &parent, PMasterData = data) handed to a fresh CCountedPointer<CEntityScriptBase>
// Leaf: ?Alloc@CEntranceGuard@CQ_ArenaHoldingScriptScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CF0B60, 145 bytes (+ int3 padding), static `__fastcall` (hidden result
//   pointer ecx, parent edx, data and me on the stack), `ret 8`, returns the result pointer.
// Identity: Ego_r.pdb ?Alloc@CEntranceGuard@CQ_ArenaHoldingScriptScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z is exactly the symbol this source emits.
//   CQ_ArenaHoldingScriptScript::Main 0x00CF0790 (slot 2 of the script vtable 0x012C60A0, which the "Q_ArenaHoldingScript" script's Alloc stores at its CScriptInfoManager::RegisterScripts registration) stores this address as the factory of the CEntityScriptBinding<CQ_ArenaHoldingScriptScript> record named "EntranceGuard" (site 0x00CF08A5).
// Option S thin row (owner ruling 2026-11-24) of 0x00CF6890: the PDB puts the functions of NScript::CQ_ArenaHoldingScriptScript::CEntranceGuard (q_arenaholdingscript.hpp) into one original object, register_scripts.obj. That unit holds this function, equal to retail with all call targets.
//   The unit is included below with no code of its own.
#include "../src/compiled/00/cf/NScriptCQArenaHoldingScriptScriptCEntranceGuard_OnPersist_00cf6890.cpp"
