// NScript::CQ_OrchardFarmRaidScript::CQ_OrchardFarmRaidScript(CScriptDataBase* data, CGameScriptInterfaceBase& game) -- quest-script constructor: the CScriptBase root, the interface and master-data pair, vtable 0x012DAF78, then the members' constructors: the comment timer, an empty crate list, four fail-reason wide strings, the objectives-reminder timer, the text-system script code string and the two crate teams (timer, two empty script things, state counters and member count zeroed)
// Leaf: ??0CQ_OrchardFarmRaidScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z
// Naming wave 18: the global stand-in g_pGameScriptInterface (0x0143E8F8) is pDSTGame, a CGameScriptInterfaceBase* (ESTABLISHED_SPELLINGS; the
//   virtual slots are the base interface's) -- name-only (the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00DCC040, 242 bytes, thiscall `ret 8`, returns this.
// Identity (proven): it stores the quest vtable 0x012DAF78 whose slot 2 is the landed CQ_OrchardFarmRaidScript::Main 0x00DCC770
//   (and slot 1 the landed RegisterMain 0x00DCC660); its only caller 0x00DD1F0B is the quest's factory. Ego_r.pdb and
//   FableWin.pdb have ??0CQ_OrchardFarmRaidScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z.
// Label: the catalog's "_global::CHeroMorphDef_CopyOrInit" is a propagated label.
// Callees: CScriptBase::CScriptBase 0x00CB8110, CWideString::CWideString() 0x0099AED0 (x4, counted loop), CCharString::CCharString()
//   0x0099E4B0, CBaseClass::CBaseClass 0x0099A2D0 (the CScriptThing default ctors); CTimer() inline: the global script interface
//   0x0143E8F8 slot 87 RegisterTimer.
// Layout: Ego_r.pdb CQ_OrchardFarmRaidScript, retail = Ego_r - 0x14 (CScriptBase 0x40), 4 lower again after the STLport CrateList
//   vector: CrateCount +0x48, CommentTimer +0x4c, CrateList +0x54, MissionSucceeded +0x60, MissionFailed +0x64, FailReasons +0x68,
//   HeroTeam +0x78, RemindHeroOfObjectivesTimer +0x80, TextSystemScriptCode +0x84, Teams (CCrateTeamManager[2], 0x40 each) +0x8c;
//   0x10c bytes. CCrateTeamManager (Ego_r.pdb, no STL): StateCounter[6], MemberCount +0x18, TeamReinforcementsTimer +0x1c,
//   MaxTeamMembers +0x20, CrateDropPos +0x24, TeamCrateCarrier +0x30, EnemyTeam +0x3c; its ctor (?? 0CCrateTeamManager in
//   Ego_r.pdb) is inlined: member ctors, then the six counters and the member count zeroed.
// Shape: the Teams loop counter lives in the dead `game` argument slot.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CSCRIPTTHING_INLINE_DTOR
#define FABLE_RETAIL_CQ_ORCHARDFARMRAIDSCRIPT_CRATETEAMMANAGER_INLINE
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_CQ_ORCHARDFARMRAIDSCRIPT_CTOR_DECL
#define FABLE_RETAIL_CQ_ORCHARDFARMRAIDSCRIPT_DTOR_DECL
#include "engine/CQ_OrchardFarmRaidScript.h"
#include "engine/CGameScriptInterfaceBase.h"
extern CGameScriptInterfaceBase* pDSTGame;   // 0x0143E8F8 ?pDSTGame@@3PAVCGameScriptInterfaceBase@@A (ESTABLISHED_SPELLINGS: the SetDSTGame writer)
// The members are constructed and destroyed in place, as in retail.
inline CTimer::CTimer() : TimerIndex(pDSTGame->RegisterTimer()) { }
inline CTimer::~CTimer() { pDSTGame->DeregisterTimer(TimerIndex); }
inline CScriptThing::CScriptThing() : CBaseClass(), PImp() { }

NScript::CQ_OrchardFarmRaidScript::CQ_OrchardFarmRaidScript(CScriptDataBase* data, CGameScriptInterfaceBase& game)
    : CLevelScriptBase<CQ_SunnyvaleMasterData>(data, game)
{
}