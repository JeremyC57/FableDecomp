// NScript::CQ_AwakeningTheOracleScript::CNecropolisGate::Alloc(CQ_AwakeningTheOracleScript& parent, CScriptDataBase* data, const CScriptThing& me) -- entity-script factory of the "NecropolisGate" binding: new CNecropolisGate(parent, data, me) (CEntityScriptBase(*parent.Game, me), ParentClass = &parent, PMasterData = data) handed to a fresh CCountedPointer<CEntityScriptBase>
// Leaf: ?Alloc@CNecropolisGate@CQ_AwakeningTheOracleScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CFC700, 145 bytes (+ int3 padding), static `__fastcall` (hidden result
//   pointer ecx, parent edx, data and me on the stack), `ret 8`, returns the result pointer.
// Identity: Ego_r.pdb ?Alloc@CNecropolisGate@CQ_AwakeningTheOracleScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z is exactly the symbol this source emits.
//   CQ_AwakeningTheOracleScript::Main 0x00CFB080 (slot 2 of the script vtable 0x012C78B0, which the "Q_AwakeningTheOracle" script's Alloc stores at its CScriptInfoManager::RegisterScripts registration) stores this address as the factory of the CEntityScriptBinding<CQ_AwakeningTheOracleScript> record named "NecropolisGate" (site 0x00CFB1FA).
// Option S thin row (owner ruling 2026-11-24) of 0x00CFC7A0: the PDB puts the functions of NScript::CQ_AwakeningTheOracleScript::CNecropolisGate (q_awakeningtheoracle.hpp) into one original object, register_scripts.obj. That unit holds this function, equal to retail with all call targets.
//   The unit is included below with no code of its own.
#include "../src/compiled/00/cf/NScriptCQAwakeningTheOracleScriptCNecropolisGate_GetParentScript_00cfc7a0.cpp"
