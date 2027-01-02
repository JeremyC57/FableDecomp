// NScript::CQR_EscortTraderScript::CM_BanditTrigger::Alloc(CQR_EscortTraderScript& parent, CScriptDataBase* data, const CScriptThing& me) -- entity-script factory of the "M_BanditTrigger" binding: new CM_BanditTrigger(parent, data, me) (CEntityScriptBase(*parent.Game, me), ParentClass = &parent, PMasterData = data) handed to a fresh CCountedPointer<CEntityScriptBase>
// Leaf: ?Alloc@CM_BanditTrigger@CQR_EscortTraderScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00E1E880, 145 bytes (+ int3 padding), static `__fastcall` (hidden result
//   pointer ecx, parent edx, data and me on the stack), `ret 8`, returns the result pointer.
// Identity: Ego_r.pdb ?Alloc@CM_BanditTrigger@CQR_EscortTraderScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z is exactly the symbol this source emits.
//   CQR_EscortTraderScript::Main 0x00E1E110 (slot 2 of the script vtable 0x012E12E0, which the "QR_EscortTrader" script's Alloc stores at its CScriptInfoManager::RegisterScripts registration) stores this address as the factory of the CEntityScriptBinding<CQR_EscortTraderScript> record named "M_BanditTrigger" (site 0x00E1E15C).
// Option S thin row (owner ruling 2026-11-24) of 0x00E205D0: the PDB puts the functions of NScript::CQR_EscortTraderScript::CM_BanditTrigger (qr_escorttrader.hpp) into one original object, register_scripts.obj. That unit holds this function, equal to retail with all call targets.
//   The unit is included below with no code of its own.
#include "../src/compiled/00/e2/NScriptCQREscortTraderScriptCMBanditTrigger_OnPersist_00e205d0.cpp"
