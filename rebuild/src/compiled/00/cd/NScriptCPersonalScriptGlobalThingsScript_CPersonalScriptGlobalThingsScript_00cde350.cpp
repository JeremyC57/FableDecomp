// NScript::CPersonalScript_GlobalThingsScript::CPersonalScript_GlobalThingsScript(CScriptDataBase* data, CGameScriptInterfaceBase& game) -- script constructor: CScriptBase base, then the CLevelScriptBase members Game = &game and MasterScriptData = data, then the script's vtable
// Leaf: ??0CPersonalScript_GlobalThingsScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CDE350, 48 bytes, `ret 8`. Stores the script vtable @ 0x012C30CC.
// Identity: that vtable is stored by the script's Alloc, which CScriptInfoManager::RegisterScripts (0x00CD52D0) registers as
//   "PersonalScript_GlobalThings" (site 0x00CD5515) -> NScript::CPersonalScript_GlobalThingsScript; the PDB name sets hold this constructor's mangled name (above).
//   Family F003 (76 byte-identical bodies): the manifest label (CEngineSubPrimitiveAnimatedMesh ctor) is propagated. The
//   out-of-line constructor has no caller in retail (the Alloc inlines its own copy).
// Option S thin row (owner ruling 2026-11-24) of 0x00CE19E0: the PDB puts the functions of NScript::CPersonalScript_GlobalThingsScript (personalscript_globalthings.hpp) into one original object, register_scripts.obj. That unit holds this function, equal to retail with all call targets.
//   The unit is included below with no code of its own.
#include "../src/compiled/00/ce/NScriptCPersonalScriptGlobalThingsScript_scalardeletingdestructor_00ce19e0.cpp"
