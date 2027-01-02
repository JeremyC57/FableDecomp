// NScript::CQ_EndGameBossBattleScript::CQ_EndGameBossBattleScript(CScriptDataBase* data, CGameScriptInterfaceBase& game) -- quest-script constructor: CScriptBase(), the data/interface pair at +0x44/+0x40, own vtable, an empty scripted-thing handle at +0x50 and an empty CScriptThing at +0x60
// Leaf: ??0CQ_EndGameBossBattleScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00D2F6B0, length 84 bytes.
// CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x0099A380 (the handle's base: vtable 0x0129A7D8, +4 nulled),
// CBaseClass::CBaseClass @ 0x0099A2D0 (the CScriptThing's base).
// Vtable 0x012CC60C has no RTTI locator (quest-script module); the chunk label "CV_MurderTwistFinalScript" is
// carried by five different constructors in the manifest (propagated), so the class is named by its vtable.
// CScriptBase: the retail NScript model from the shared headers (FABLE_RETAIL_NSCRIPT: CScriptBase :
//   CBaseClassNonCopyable : CBaseClass, vtable 0x012C1648, 5 slots, 0x40).
// Naming wave 35: identity level-script ctor: called by the Alloc 00d34410 on the new block, stores script vtable 012cc60c; PDB ??0CQ_EndGameBossBattleScript@NScript@@QAE@PAVCScriptDataBase@@...; outer CQ_EndGameBossBattleScript proven by its Main 00d2f7f0 entity registrations; was CVtable_012cc60c::CVtable_012cc60c (wave3/labels_alloc.tsv); PDB ??0CQ_EndGameBossBattleScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z in FableWin.pdb.
//   Was `??0CVtable_012cc60c@@QAE@PAX0@Z`; the class is renamed into NScript and takes the PDB parameter types, handed to the row's
//   argument-carrying base model unchanged (data = the first argument, stored at +0x44; the interface at +0x40); same bytes.
// Option S thin row (owner ruling 2026-11-24) of 0x00D34440: the PDB puts the functions of NScript::CQ_EndGameBossBattleScript (q_endgamebossbattle.hpp) into one original object, register_scripts.obj. That unit holds this function, equal to retail with all call targets.
//   The unit is included below with no code of its own.
#include "../src/compiled/00/d3/NScriptCQEndGameBossBattleScript_scalardeletingdestructor_00d34440.cpp"
