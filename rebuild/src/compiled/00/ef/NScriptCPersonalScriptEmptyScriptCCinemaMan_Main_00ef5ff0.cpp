// NScript::CPersonalScript_EmptyScript::CCinemaMan::Main() -- the cinema test man: guard the thread with "Me and the three cinema markers and both look-at targets are alive", take scripted control, then while the thread runs answer an aggressive / non-aggressive hero special ability with a screen message, or, when the hero talks to him, play the father-intro speech lines under a paused movie
// Leaf: ?Main@CCinemaMan@CPersonalScript_EmptyScript@NScript@@EAEXXZ
// Flags: none
// Unit: this file includes the landed file of 0x00E1ED50 (escort trader script) by its repository path, because CTraderToEscort::Main 0x00E20600 in it is the first caller
//   of ~CIsThingAlive 0x00E241B0 in Fable.exe, and VC7.1 writes the shared predicate functions by who comes first. Both scripts are parts of register_scripts.obj (FableWin.pdb).
//   Fidelity: scaffolding, not retail: there the scripts are separate headers of one .cpp, not a source file that includes another.
//   Thin rows of this file: 0x00EF5840, 0x00EF6F40, 0x00EF6FE0, 0x00EF7060.
// CCinemaMan::Main is the only function of Fable.exe with predicates of five and six terms: its constructors call the copy constructors 0x00EF6F40, 0x00EF6FE0, 0x00EF7060.
#include "../src/compiled/00/e1/NScriptCQREscortTraderScriptCAttackingBandit_Alloc_00e1ed50.cpp"
#define FABLE_RETAIL_CPERSONALSCRIPT_EMPTYSCRIPT_ENTITIES
#define FABLE_RETAIL_BANDITWALKER_FACTORY_PASS31
#define FABLE_RETAIL_BANDITWALKER_MAIN_PASS31
#define FABLE_RETAIL_CINEMA_ORIGINAL_FACTORY_PASS31
#define FABLE_RETAIL_CINEMA_ORIGINAL_BODY_PASS31
#include "engine/CEmptyData.h"
#if defined(_MSC_VER) && _MSC_VER < 1400
#define for if(0){}else for
#endif
#include "engine/CPersonalScript_EmptyScript.h"
#if defined(_MSC_VER) && _MSC_VER < 1400
#undef for
#endif

// Fidelity: scaffolding, not retail: these two helpers stand for the registration of the entity scripts, which takes the address of each Alloc.
namespace {
typedef NScript::CPersonalScript_EmptyScript EmptyScript;
typedef CCountedPointer<CEntityScriptBase> (FABLE_FASTCALL *EmptyScriptFactory)(EmptyScript&, CScriptDataBase*, const CScriptThing&);
EmptyScriptFactory ReferenceBanditWalker() { return &EmptyScript::CBanditWalker::Alloc; }
EmptyScriptFactory ReferenceCinemaMan() { return &EmptyScript::CCinemaMan::Alloc; }
}
