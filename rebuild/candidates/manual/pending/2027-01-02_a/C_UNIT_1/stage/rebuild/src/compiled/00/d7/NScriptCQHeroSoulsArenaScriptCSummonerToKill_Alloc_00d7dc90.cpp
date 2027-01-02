// NScript::CQ_HeroSoulsArenaScript::CSummonerToKill::Alloc(CQ_HeroSoulsArenaScript& parent, CScriptDataBase* data, const CScriptThing& me) -- entity-script factory of the "SummonerToKill" binding: new CSummonerToKill(parent, data, me) (CEntityScriptBase(*parent.Game, me), ParentClass = &parent, PMasterData = data) handed to a fresh CCountedPointer<CEntityScriptBase>
// Leaf: ?Alloc@CSummonerToKill@CQ_HeroSoulsArenaScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00D7DC90, 145 bytes (+ int3 padding), static `__fastcall` (hidden result
//   pointer ecx, parent edx, data and me on the stack), `ret 8`, returns the result pointer.
// Identity: Ego_r.pdb ?Alloc@CSummonerToKill@CQ_HeroSoulsArenaScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z is exactly the symbol this source emits.
//   CQ_HeroSoulsArenaScript::Main 0x00D7C890 (slot 2 of the script vtable 0x012D3994, which the "Q_HeroSoulsArena" script's Alloc stores at its CScriptInfoManager::RegisterScripts registration) stores this address as the factory of the CEntityScriptBinding<CQ_HeroSoulsArenaScript> record named "SummonerToKill" (site 0x00D7C952).
// Option S thin row (owner ruling 2026-11-24) of 0x00D7DD60: the PDB puts the functions of NScript::CQ_HeroSoulsArenaScript::CSummonerToKill (q_herosoulsarena.hpp) into one original object, register_scripts.obj. That unit holds this function, equal to retail with all call targets.
//   The unit is included below with no code of its own.
#include "../src/compiled/00/d7/NScriptCQHeroSoulsArenaScriptCSummonerToKill_scalardeletingdestructor_00d7dd60.cpp"
