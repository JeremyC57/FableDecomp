// NScript::CPersonalScript_GlobalThingsScript::CKG_Gate::Alloc(CPersonalScript_GlobalThingsScript& parent, CScriptDataBase* data, const CScriptThing& me) -- entity-script factory of the "KG_Gate" binding: new CKG_Gate(parent, data, me) (CEntityScriptBase(*parent.Game, me), ParentClass = &parent, PMasterData = data) handed to a fresh CCountedPointer<CEntityScriptBase>
// Leaf: ?Alloc@CKG_Gate@CPersonalScript_GlobalThingsScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CDF190, 145 bytes (+ int3 padding), static `__fastcall` (hidden result
//   pointer ecx, parent edx, data and me on the stack), `ret 8`, returns the result pointer.
// Identity: Ego_r.pdb ?Alloc@CKG_Gate@CPersonalScript_GlobalThingsScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z is exactly the symbol this source emits.
//   CPersonalScript_GlobalThingsScript::Main 0x00CDE420 (slot 2 of the script vtable 0x012C30CC, which the "PersonalScript_GlobalThings" script's Alloc stores at its CScriptInfoManager::RegisterScripts registration) stores this address as the factory of the CEntityScriptBinding<CPersonalScript_GlobalThingsScript> record named "KG_Gate" (site 0x00CDE660).
// Option S thin row (owner ruling 2026-11-24) of 0x00CDF240: the PDB puts the functions of NScript::CPersonalScript_GlobalThingsScript::CKG_Gate (personalscript_globalthings.hpp) into one original object, register_scripts.obj. That unit holds this function, equal to retail with all call targets.
//   The unit is included below with no code of its own.
#include "../src/compiled/00/cd/NScriptCPersonalScriptGlobalThingsScriptCKGGate_scalardeletingdestructor_00cdf240.cpp"
