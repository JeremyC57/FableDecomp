// NScript::CQ_DragonBossFightScript::CDBSummoner::Alloc(CQ_DragonBossFightScript& parent, CScriptDataBase* data, const CScriptThing& me) -- entity-script factory of the "DBSummoner" binding: new CDBSummoner(parent, data, me) (CEntityScriptBase(*parent.Game, me), ParentClass = &parent, PMasterData = data) handed to a fresh CCountedPointer<CEntityScriptBase>
// Leaf: ?Alloc@CDBSummoner@CQ_DragonBossFightScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00D25E30, 145 bytes (+ int3 padding), static `__fastcall` (hidden result
//   pointer ecx, parent edx, data and me on the stack), `ret 8`, returns the result pointer.
// Identity: Ego_r.pdb ?Alloc@CDBSummoner@CQ_DragonBossFightScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z is exactly the symbol this source emits.
//   CQ_DragonBossFightScript::Main 0x00D255E0 (slot 2 of the script vtable 0x012CB70C, which the "Q_DragonBossFight" script's Alloc stores at its CScriptInfoManager::RegisterScripts registration) stores this address as the factory of the CEntityScriptBinding<CQ_DragonBossFightScript> record named "DBSummoner" (site 0x00D256FB).
// Option S thin row (owner ruling 2026-11-24) of 0x00D25ED0: the PDB puts the functions of NScript::CQ_DragonBossFightScript::CDBSummoner (q_dragonbossfight.hpp) into one original object, register_scripts.obj. That unit holds this function, equal to retail with all call targets.
//   The unit is included below with no code of its own.
#include "../src/compiled/00/d2/NScriptCQDragonBossFightScriptCDBSummoner_GetParentScript_00d25ed0.cpp"
