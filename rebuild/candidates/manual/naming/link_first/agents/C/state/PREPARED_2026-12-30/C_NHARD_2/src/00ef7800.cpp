// NScript::CPersonalScript_EmptyScript::COpinionMan::Main() -- the hero-guide "opinion man": runs only while Me and the HeroGuideDude are conscious and alive; every time the hero talks to him he switches whether the hero guide shows the quest cards
// Leaf: ?Main@COpinionMan@CPersonalScript_EmptyScript@NScript@@EAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EF7800, 627 bytes; slot 1 of the class table 0x012F63B4.
// Name: Ego_r.pdb and FableWin.pdb. The body is in engine/CPersonalScript_EmptyScript.h (FABLE_RETAIL_OPINION_MAN_PASS33), as an inline function of the class like in the debug build.
// Callees: CCharString 0x0099EBF0 / 0x0099EAE0, ~CScriptThing 0x004AA840, its copy constructor 0x004ABE90, CPredicate_And<CIsThingConscious, CIsThingAlive> 0x00EF7B50, ~CIsThingConscious 0x00EF7AB0, ~CIsThingAlive 0x00E241B0, SetPredicate 0x00F35B10, IsActiveThreadTerminating 0x00F35B30.
// TU: thin row of 0x00EF84D0 (register_scripts.obj); included below with no code of its own.
#include "../src/compiled/00/ef/NScriptCPersonalScriptEmptyScriptCFollower_Main_00ef84d0.cpp"
