// NScript::CQ_BreakSiegeScript::CGuardHoldingBandit::Alloc(CQ_BreakSiegeScript& parent, CScriptDataBase* data, const CScriptThing& me) -- entity-script factory of the "GuardHoldingBandit" binding: new CGuardHoldingBandit(parent, data, me) (CEntityScriptBase(*parent.Game, me), ParentClass = &parent, PMasterData = data) handed to a fresh CCountedPointer<CEntityScriptBase>
// Leaf: ?Alloc@CGuardHoldingBandit@CQ_BreakSiegeScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00D1E230, 145 bytes (+ int3 padding), static `__fastcall` (hidden result
//   pointer ecx, parent edx, data and me on the stack), `ret 8`, returns the result pointer.
// Identity: Ego_r.pdb ?Alloc@CGuardHoldingBandit@CQ_BreakSiegeScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z is exactly the symbol this source emits.
//   CQ_BreakSiegeScript::Main 0x00D1D100 (slot 2 of the script vtable 0x012CAB18, which the "Q_BreakSiege" script's Alloc stores at its CScriptInfoManager::RegisterScripts registration) stores this address as the factory of the CEntityScriptBinding<CQ_BreakSiegeScript> record named "GuardHoldingBandit" (site 0x00D1D42D).
// Option S thin row (owner ruling 2026-11-24) of 0x00D1E2E0: the PDB puts the functions of NScript::CQ_BreakSiegeScript::CGuardHoldingBandit (q_breaksiege.hpp) into one original object, register_scripts.obj. That unit holds this function, equal to retail with all call targets.
//   The unit is included below with no code of its own.
#include "../src/compiled/00/d1/NScriptCQBreakSiegeScriptCGuardHoldingBandit_OnPredicateFail_00d1e2e0.cpp"
