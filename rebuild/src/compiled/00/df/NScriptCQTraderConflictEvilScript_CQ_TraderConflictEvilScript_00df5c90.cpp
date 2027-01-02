// NScript::CQ_TraderConflictEvilScript::CQ_TraderConflictEvilScript(CScriptDataBase* data, CGameScriptInterfaceBase& game) -- quest-script constructor: CScriptBase(), the data/interface pair at +0x44/+0x40, own vtable, three cleared words and a timer registered with the game script interface
// Leaf: ??0CQ_TraderConflictEvilScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z
// Naming wave 18: the global stand-in g_pGameScriptInterface (0x0143E8F8) is pDSTGame, a CGameScriptInterfaceBase* (ESTABLISHED_SPELLINGS; the
//   virtual slots are the base interface's) -- name-only (the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00DF5C90, length 62 bytes.
// Unit: this file holds the constructor and, behind it, Alloc 0x00DFA020 (thin row), which has the constructor expanded in it.
// Callees: CScriptBase::CScriptBase @ 0x00CB8110 (the manifest's "CHeroMorphDef" label is propagated),
// CGameScriptInterface::RegisterTimer (slot 87, +0x15c) through the interface global @ 0x0143E8F8.
// Vtable 0x012DE6A4 (no RTTI, quest-script module).
// Shape: the shared engine/CQ_TraderConflictEvilScript.h. CLevelScriptBase<T>'s constructor stores the two arguments before this class's
//   vtable; the three zero stores after it are the empty vector AllCreatures (+0x48), RegisterTimer is the constructor of ScreamOutTimer
//   (+0x6c); `ret 8`, `this` in eax. The implicit destructor is written into the deleting destructor 0x00DFA080 as there.
// Naming wave 35: identity out-of-line copy of the ctor the Alloc 00dfa020 inlines: base CScriptBase ctor 0x00CB8110 on ecx, stores script vtable 012de6a4, ret 8 (two args); PDB ??0CQ_TraderConflictEvilScript@NScript@@QAE@PAVCScriptDataBase@@...; outer CQ_TraderConflictEvilScript proven by its Main 00df6010 entity registrations; was CVtable_012de6a4::CVtable_012de6a4 (wave3/labels_alloc.tsv); PDB ??0CQ_TraderConflictEvilScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z in FableWin.pdb.
//   Before that `??0CV_SwordInTheStoneScript@@QAE@PAX0@Z` (manifest label).
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE            // ~vector<CScriptThing> 0x008AC970 is called by 0x00DFA080
#define FABLE_RETAIL_CQ_TRADERCONFLICTEVILSCRIPT_CTOR
#define FABLE_RETAIL_CQ_TRADERCONFLICTEVILSCRIPT_ALLOC
#include "fable_string.h"
#include "engine/CGameScriptInterface.h"
extern CGameScriptInterfaceBase* pDSTGame;   // 0x0143E8F8 ?pDSTGame@@3PAVCGameScriptInterfaceBase@@A (ESTABLISHED_SPELLINGS: the SetDSTGame writer)
#include "engine/CTimer.h"
inline CTimer::CTimer() : TimerIndex(pDSTGame->RegisterTimer()) { }
#include "engine/CQ_TraderConflictEvilScript.h"

// Inline: in FableWin.pdb the constructor and Alloc stand in the class (register_scripts.obj, q_traderconflictevil.hpp line 2).
inline NScript::CQ_TraderConflictEvilScript::CQ_TraderConflictEvilScript(CScriptDataBase* data, CGameScriptInterfaceBase& game)
    : CLevelScriptBase<CQ_SunnyvaleMasterData>(data, game)
{
}

// 0x00DFA020, 92 bytes, static __fastcall: new(0x70), then the constructor above, expanded; no memory gives 0. Registered at 0x00CD76B3.
CScriptBase* FABLE_FASTCALL NScript::CQ_TraderConflictEvilScript::Alloc(CScriptDataBase* data, CGameScriptInterfaceBase& game)
{
    return new CQ_TraderConflictEvilScript(data, game);
}
