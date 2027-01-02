// NScript::CQ_BanditCampScript::CGate1GuardInner::Alloc(CQ_BanditCampScript& parent, CScriptDataBase* data, const CScriptThing& me) -- entity-script factory of the "Gate1GuardInner" binding: new CGate1GuardInner(parent, data, me) (CEntityScriptBase(*parent.Game, me), ParentClass = &parent, PMasterData = data) handed to a fresh CCountedPointer<CEntityScriptBase>
// Leaf: ?Alloc@CGate1GuardInner@CQ_BanditCampScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00D02A70, 145 bytes (+ int3 padding), static `__fastcall` (hidden result
//   pointer ecx, parent edx, data and me on the stack), `ret 8`, returns the result pointer.
// Identity: Ego_r.pdb ?Alloc@CGate1GuardInner@CQ_BanditCampScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z is exactly the symbol this source emits.
//   CQ_BanditCampScript::Main 0x00D00AF0 (slot 2 of the script vtable 0x012C8300, which the "Q_BanditCamp" script's Alloc stores at its CScriptInfoManager::RegisterScripts registration) stores this address as the factory of the CEntityScriptBinding<CQ_BanditCampScript> record named "Gate1GuardInner" (site 0x00D00BA3).
// Option S thin row (owner ruling 2026-11-24) of 0x00D02B10: the PDB puts the functions of NScript::CQ_BanditCampScript::CGate1GuardInner (q_banditcamp.hpp) into one original object, register_scripts.obj. That unit holds this function, equal to retail with all call targets.
//   The unit is included below with no code of its own.
#include "../src/compiled/00/d0/NScriptCQBanditCampScriptCGate1GuardInner_GetParentScript_00d02b10.cpp"
