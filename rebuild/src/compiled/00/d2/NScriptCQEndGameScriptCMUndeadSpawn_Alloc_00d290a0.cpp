// NScript::CQ_EndGameScript::CM_UndeadSpawn::Alloc(CQ_EndGameScript& parent, CScriptDataBase* data, const CScriptThing& me) -- entity-script factory of the "M_UndeadSpawn" binding: new CM_UndeadSpawn(parent, data, me) (CEntityScriptBase(*parent.Game, me), ParentClass = &parent, PMasterData = data) handed to a fresh CCountedPointer<CEntityScriptBase>
// Leaf: ?Alloc@CM_UndeadSpawn@CQ_EndGameScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00D290A0, 145 bytes (+ int3 padding), static `__fastcall` (hidden result
//   pointer ecx, parent edx, data and me on the stack), `ret 8`, returns the result pointer.
// Identity: Ego_r.pdb ?Alloc@CM_UndeadSpawn@CQ_EndGameScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z is exactly the symbol this source emits.
//   CQ_EndGameScript::Main 0x00D27460 (slot 2 of the script vtable 0x012CBA58, which the "Q_EndGame" script's Alloc stores at its CScriptInfoManager::RegisterScripts registration) stores this address as the factory of the CEntityScriptBinding<CQ_EndGameScript> record named "M_UndeadSpawn" (site 0x00D2757E).
// Option S thin row (owner ruling 2026-11-24) of 0x00D29210: the PDB puts the functions of NScript::CQ_EndGameScript::CM_UndeadSpawn (q_endgame.hpp) into one original object, register_scripts.obj. That unit holds this function, equal to retail with all call targets.
//   The unit is included below with no code of its own.
#include "../src/compiled/00/d2/NScriptCQEndGameScriptCMUndeadSpawn_scalardeletingdestructor_00d29210.cpp"
