// NScript::CQ_GuildTrainingScript::CSkillApprentice::Alloc(CQ_GuildTrainingScript& parent, CScriptDataBase* data, const CScriptThing& me) -- entity-script factory of the "SkillApprentice" binding: new CSkillApprentice(parent, data, me) (CEntityScriptBase(*parent.Game, me), ParentClass = &parent, PMasterData = data) handed to a fresh CCountedPointer<CEntityScriptBase>
// Leaf: ?Alloc@CSkillApprentice@CQ_GuildTrainingScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00D41B10, 145 bytes (+ int3 padding), static `__fastcall` (hidden result
//   pointer ecx, parent edx, data and me on the stack), `ret 8`, returns the result pointer.
// Identity: Ego_r.pdb ?Alloc@CSkillApprentice@CQ_GuildTrainingScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z is exactly the symbol this source emits.
//   CQ_GuildTrainingScript::Main 0x00D3BC60 (slot 2 of the script vtable 0x012CD458, which the "Q_GuildTraining" script's Alloc stores at its CScriptInfoManager::RegisterScripts registration) stores this address as the factory of the CEntityScriptBinding<CQ_GuildTrainingScript> record named "SkillApprentice" (site 0x00D3C21E).
// Option S thin row (owner ruling 2026-11-24) of 0x00D41BB0: the PDB puts the functions of NScript::CQ_GuildTrainingScript::CSkillApprentice (q_guildtraining.hpp) into one original object, register_scripts.obj. That unit holds this function, equal to retail with all call targets.
//   The unit is included below with no code of its own.
#include "../src/compiled/00/d4/NScriptCQGuildTrainingScriptCSkillApprentice_GetParentScript_00d41bb0.cpp"
