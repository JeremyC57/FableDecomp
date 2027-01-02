// NScript::CQ_EndGameBossBattleScript::CSwordVoid::Alloc(CQ_EndGameBossBattleScript& parent, CScriptDataBase* data, const CScriptThing& me) -- entity-script factory of the "SwordVoid" binding: new CSwordVoid(parent, data, me) (CEntityScriptBase(*parent.Game, me), ParentClass = &parent, PMasterData = data) handed to a fresh CCountedPointer<CEntityScriptBase>
// Leaf: ?Alloc@CSwordVoid@CQ_EndGameBossBattleScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00D2FCE0, 145 bytes (+ int3 padding), static `__fastcall` (hidden result
//   pointer ecx, parent edx, data and me on the stack), `ret 8`, returns the result pointer.
// Identity: Ego_r.pdb ?Alloc@CSwordVoid@CQ_EndGameBossBattleScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z is exactly the symbol this source emits.
//   CQ_EndGameBossBattleScript::Main 0x00D2F7F0 (slot 2 of the script vtable 0x012CC60C, which the "Q_EndGameBossBattle" script's Alloc stores at its CScriptInfoManager::RegisterScripts registration) stores this address as the factory of the CEntityScriptBinding<CQ_EndGameBossBattleScript> record named "SwordVoid" (site 0x00D2F83C).
// Option S thin row (owner ruling 2026-11-24) of 0x00D2FD80: the PDB puts the functions of NScript::CQ_EndGameBossBattleScript::CSwordVoid (q_endgamebossbattle.hpp) into one original object, register_scripts.obj. That unit holds this function, equal to retail with all call targets.
//   The unit is included below with no code of its own.
#include "../src/compiled/00/d2/NScriptCQEndGameBossBattleScriptCSwordVoid_GetParentScript_00d2fd80.cpp"
