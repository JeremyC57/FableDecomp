// NScript::CQ_BanditCampBossBattleScript::CQ_BanditCampBossBattleScript(CScriptDataBase* data, CGameScriptInterfaceBase& game) -- script constructor: CScriptBase base, then the CLevelScriptBase members Game = &game and MasterScriptData = data, then the script's vtable
// Leaf: ??0CQ_BanditCampBossBattleScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00D035E0, 48 bytes, `ret 8`. Stores the script vtable @ 0x012C88E0.
// Identity: that vtable is stored by the script's Alloc, which CScriptInfoManager::RegisterScripts (0x00CD52D0) registers as
//   "Q_BanditCampBossBattle" (site 0x00CD5AA0) -> NScript::CQ_BanditCampBossBattleScript; the PDB name sets hold this constructor's mangled name (above).
//   Family F003 (76 byte-identical bodies): the manifest label (CEngineSubPrimitiveAnimatedMesh ctor) is propagated. The
//   out-of-line constructor has no caller in retail (the Alloc inlines its own copy).
// Option S thin row (owner ruling 2026-11-24) of 0x00D12960: the PDB puts the functions of NScript::CQ_BanditCampBossBattleScript (q_banditcampbossbattle.hpp) into one original object, register_scripts.obj. That unit holds this function, equal to retail with all call targets.
//   The unit is included below with no code of its own.
#include "../src/compiled/00/d1/NScriptCQBanditCampBossBattleScript_scalardeletingdestructor_00d12960.cpp"
