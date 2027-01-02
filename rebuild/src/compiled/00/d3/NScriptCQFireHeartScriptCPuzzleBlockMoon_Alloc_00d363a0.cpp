// NScript::CQ_FireHeartScript::CPuzzleBlockMoon::Alloc(CQ_FireHeartScript& parent, CScriptDataBase* data, const CScriptThing& me) -- entity-script factory of the "PuzzleBlockMoon" binding: new CPuzzleBlockMoon(parent, data, me) (CEntityScriptBase(*parent.Game, me), ParentClass = &parent, PMasterData = data) handed to a fresh CCountedPointer<CEntityScriptBase>
// Leaf: ?Alloc@CPuzzleBlockMoon@CQ_FireHeartScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00D363A0, 145 bytes (+ int3 padding), static `__fastcall` (hidden result
//   pointer ecx, parent edx, data and me on the stack), `ret 8`, returns the result pointer.
// Identity: Ego_r.pdb ?Alloc@CPuzzleBlockMoon@CQ_FireHeartScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z is exactly the symbol this source emits.
//   CQ_FireHeartScript::Main 0x00D35090 (slot 2 of the script vtable 0x012CCB90, which the "Q_FireHeart" script's Alloc stores at its CScriptInfoManager::RegisterScripts registration) stores this address as the factory of the CEntityScriptBinding<CQ_FireHeartScript> record named "PuzzleBlockMoon" (site 0x00D35142).
// Option S thin row (owner ruling 2026-11-24) of 0x00D36440: the PDB puts the functions of NScript::CQ_FireHeartScript::CPuzzleBlockMoon (q_fireheart.hpp) into one original object, register_scripts.obj. That unit holds this function, equal to retail with all call targets.
//   The unit is included below with no code of its own.
#include "../src/compiled/00/d3/NScriptCQFireHeartScriptCPuzzleBlockMoon_GetParentScript_00d36440.cpp"
