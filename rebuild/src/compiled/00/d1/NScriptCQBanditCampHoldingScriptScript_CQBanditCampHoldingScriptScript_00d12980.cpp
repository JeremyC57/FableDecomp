// NScript::CQ_BanditCampHoldingScriptScript::CQ_BanditCampHoldingScriptScript(CScriptDataBase* data, CGameScriptInterfaceBase& game) -- script constructor: CScriptBase base, then the CLevelScriptBase members Game = &game and MasterScriptData = data, then the script's vtable
// Leaf: ??0CQ_BanditCampHoldingScriptScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00D12980, 48 bytes, `ret 8`. Stores the script vtable @ 0x012C9E14.
// Identity: that vtable is stored by the script's Alloc, which CScriptInfoManager::RegisterScripts (0x00CD52D0) registers as
//   "Q_BanditCampHoldingScript" (site 0x00CD5B39) -> NScript::CQ_BanditCampHoldingScriptScript; the PDB name sets hold this constructor's mangled name (above).
//   Family F003 (76 byte-identical bodies): the manifest label (CEngineSubPrimitiveAnimatedMesh ctor) is propagated. The
//   out-of-line constructor has no caller in retail (the Alloc inlines its own copy).
// Option S thin row (owner ruling 2026-11-24) of 0x00D12C20: the PDB puts the functions of NScript::CQ_BanditCampHoldingScriptScript (q_banditcampholdingscript.hpp) into one original object, register_scripts.obj. That unit holds this function, equal to retail with all call targets.
//   The unit is included below with no code of its own.
#include "../src/compiled/00/d1/NScriptCQBanditCampHoldingScriptScript_OnPersist_00d12c20.cpp"
