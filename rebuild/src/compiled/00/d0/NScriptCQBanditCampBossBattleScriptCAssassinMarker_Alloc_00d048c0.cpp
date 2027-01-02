// NScript::CQ_BanditCampBossBattleScript::CAssassinMarker::Alloc(CQ_BanditCampBossBattleScript& parent, CScriptDataBase* data, const CScriptThing& me) -- entity-script factory of the "AssassinMarker" binding: new CAssassinMarker(parent, data, me) (CEntityScriptBase(*parent.Game, me), ParentClass = &parent, PMasterData = data) handed to a fresh CCountedPointer<CEntityScriptBase>
// Leaf: ?Alloc@CAssassinMarker@CQ_BanditCampBossBattleScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00D048C0, 145 bytes (+ int3 padding), static `__fastcall` (hidden result
//   pointer ecx, parent edx, data and me on the stack), `ret 8`, returns the result pointer.
// Identity: Ego_r.pdb ?Alloc@CAssassinMarker@CQ_BanditCampBossBattleScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z is exactly the symbol this source emits.
//   CQ_BanditCampBossBattleScript::Main 0x00D038E0 (slot 2 of the script vtable 0x012C88E0, which the "Q_BanditCampBossBattle" script's Alloc stores at its CScriptInfoManager::RegisterScripts registration) stores this address as the factory of the CEntityScriptBinding<CQ_BanditCampBossBattleScript> record named "AssassinMarker" (site 0x00D039FB).
// Option S thin row (owner ruling 2026-11-24) of 0x00D04960: the PDB puts the functions of NScript::CQ_BanditCampBossBattleScript::CAssassinMarker (q_banditcampbossbattle.hpp) into one original object, register_scripts.obj. That unit holds this function, equal to retail with all call targets.
//   The unit is included below with no code of its own.
#include "../src/compiled/00/d0/NScriptCQBanditCampBossBattleScriptCAssassinMarker_GetParentScript_00d04960.cpp"
