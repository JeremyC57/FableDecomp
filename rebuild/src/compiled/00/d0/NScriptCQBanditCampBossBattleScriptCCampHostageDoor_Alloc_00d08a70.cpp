// NScript::CQ_BanditCampBossBattleScript::CCampHostageDoor::Alloc(CQ_BanditCampBossBattleScript& parent, CScriptDataBase* data, const CScriptThing& me) -- entity-script factory of the "CampHostageDoor" binding: new CCampHostageDoor(parent, data, me) (CEntityScriptBase(*parent.Game, me), ParentClass = &parent, PMasterData = data) handed to a fresh CCountedPointer<CEntityScriptBase>
// Leaf: ?Alloc@CCampHostageDoor@CQ_BanditCampBossBattleScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00D08A70, 145 bytes (+ int3 padding), static `__fastcall` (hidden result
//   pointer ecx, parent edx, data and me on the stack), `ret 8`, returns the result pointer.
// Identity: Ego_r.pdb ?Alloc@CCampHostageDoor@CQ_BanditCampBossBattleScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z is exactly the symbol this source emits.
//   CQ_BanditCampBossBattleScript::Main 0x00D038E0 (slot 2 of the script vtable 0x012C88E0, which the "Q_BanditCampBossBattle" script's Alloc stores at its CScriptInfoManager::RegisterScripts registration) stores this address as the factory of the CEntityScriptBinding<CQ_BanditCampBossBattleScript> record named "CampHostageDoor" (site 0x00D03CC5).
// Option S thin row (owner ruling 2026-11-24) of 0x00D08B10: the PDB puts the functions of NScript::CQ_BanditCampBossBattleScript::CCampHostageDoor (q_banditcampbossbattle.hpp) into one original object, register_scripts.obj. That unit holds this function, equal to retail with all call targets.
//   The unit is included below with no code of its own.
#include "../src/compiled/00/d0/NScriptCQBanditCampBossBattleScriptCCampHostageDoor_GetParentScript_00d08b10.cpp"
