// NScript::CQ_BreakSiegeScript::CKG_Sheriff::Alloc(CQ_BreakSiegeScript& parent, CScriptDataBase* data, const CScriptThing& me) -- entity-script factory of the "KG_Sheriff" binding: new CKG_Sheriff(parent, data, me) (CEntityScriptBase(*parent.Game, me), ParentClass = &parent, PMasterData = data) handed to a fresh CCountedPointer<CEntityScriptBase>
// Leaf: ?Alloc@CKG_Sheriff@CQ_BreakSiegeScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00D1DF20, 145 bytes (+ int3 padding), static `__fastcall` (hidden result
//   pointer ecx, parent edx, data and me on the stack), `ret 8`, returns the result pointer.
// Identity: Ego_r.pdb ?Alloc@CKG_Sheriff@CQ_BreakSiegeScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z is exactly the symbol this source emits.
//   CQ_BreakSiegeScript::Main 0x00D1D100 (slot 2 of the script vtable 0x012CAB18, which the "Q_BreakSiege" script's Alloc stores at its CScriptInfoManager::RegisterScripts registration) stores this address as the factory of the CEntityScriptBinding<CQ_BreakSiegeScript> record named "KG_Sheriff" (site 0x00D1D3C9).
// Option S thin row (owner ruling 2026-11-24) of 0x00D21010: the PDB puts the functions of NScript::CQ_BreakSiegeScript::CKG_Sheriff (q_breaksiege.hpp) into one original object, register_scripts.obj. That unit holds this function, equal to retail with all call targets.
//   The unit is included below with no code of its own.
#include "../src/compiled/00/d2/NScriptCQBreakSiegeScriptCKGSheriff_OnPersist_00d21010.cpp"
