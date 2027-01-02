// NScript::CQ_EndGameFocalSitesScript::CEndGameJackOfBlades::Alloc(CQ_EndGameFocalSitesScript& parent, CScriptDataBase* data, const CScriptThing& me) -- entity-script factory of the "EndGameJackOfBlades" binding: new CEndGameJackOfBlades(parent, data, me) (CEntityScriptBase(*parent.Game, me), ParentClass = &parent, PMasterData = data) handed to a fresh CCountedPointer<CEntityScriptBase>
// Leaf: ?Alloc@CEndGameJackOfBlades@CQ_EndGameFocalSitesScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00D2C260, 145 bytes (+ int3 padding), static `__fastcall` (hidden result
//   pointer ecx, parent edx, data and me on the stack), `ret 8`, returns the result pointer.
// Identity: Ego_r.pdb ?Alloc@CEndGameJackOfBlades@CQ_EndGameFocalSitesScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z is exactly the symbol this source emits.
//   CQ_EndGameFocalSitesScript::Main 0x00D2AA40 (slot 2 of the script vtable 0x012CBEB4, which the "Q_EndGameFocalSites" script's Alloc stores at its CScriptInfoManager::RegisterScripts registration) stores this address as the factory of the CEntityScriptBinding<CQ_EndGameFocalSitesScript> record named "EndGameJackOfBlades" (site 0x00D2AD9E).
// Option S thin row (owner ruling 2026-11-24) of 0x00D2C300: the PDB puts the functions of NScript::CQ_EndGameFocalSitesScript::CEndGameJackOfBlades (q_endgamefocalsites.hpp) into one original object, register_scripts.obj. That unit holds this function, equal to retail with all call targets.
//   The unit is included below with no code of its own.
#include "../src/compiled/00/d2/NScriptCQEndGameFocalSitesScriptCEndGameJackOfBlades_GetParentScript_00d2c300.cpp"
