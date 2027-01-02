// NScript::CV_AssassinAttacksScript::CAttackingAssassin::Alloc(CV_AssassinAttacksScript& parent, CScriptDataBase* data, const CScriptThing& me) -- entity-script factory of the "AttackingAssassin" binding: new CAttackingAssassin(parent, data, me) (CEntityScriptBase(*parent.Game, me), ParentClass = &parent, PMasterData = data) handed to a fresh CCountedPointer<CEntityScriptBase>
// Leaf: ?Alloc@CAttackingAssassin@CV_AssassinAttacksScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00E382C0, 145 bytes (+ int3 padding), static `__fastcall` (hidden result
//   pointer ecx, parent edx, data and me on the stack), `ret 8`, returns the result pointer.
// Identity: Ego_r.pdb ?Alloc@CAttackingAssassin@CV_AssassinAttacksScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z is exactly the symbol this source emits.
//   CV_AssassinAttacksScript::Main 0x00E377D0 (slot 2 of the script vtable 0x012E35B0, which the "V_AssassinAttacks" script's Alloc stores at its CScriptInfoManager::RegisterScripts registration) stores this address as the factory of the CEntityScriptBinding<CV_AssassinAttacksScript> record named "AttackingAssassin" (site 0x00E37882).
// Option S thin row (owner ruling 2026-11-24) of 0x00E38370: the PDB puts the functions of NScript::CV_AssassinAttacksScript::CAttackingAssassin (v_assassinattacks.hpp) into one original object, register_scripts.obj. That unit holds this function, equal to retail with all call targets.
//   The unit is included below with no code of its own.
#include "../src/compiled/00/e3/NScriptCVAssassinAttacksScriptCAttackingAssassin_OnPredicateFail_00e38370.cpp"
