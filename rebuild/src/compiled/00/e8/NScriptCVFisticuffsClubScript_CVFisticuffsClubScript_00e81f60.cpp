// NScript::CV_FisticuffsClubScript::CV_FisticuffsClubScript(CScriptDataBase* data, CGameScriptInterfaceBase& game) -- quest-script ctor: script base, interface/data pair, vtable 0x012EAF14, the two fighter timers, the SFighterOne/SFighterTwo/Village script things and the five RegionNames strings
// Leaf: ??0CV_FisticuffsClubScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E81F60, 167 bytes (padded to 176), `ret 8`.
// Identity: factory 0x00E8B700 (`push 0C8h`, this ctor) registered at 0x00CD8968; size 0xc8 = Ego_r.pdb 220 - 0x14
//   (the retail CScriptBase is 0x14 bytes smaller), the members line up at PDB - 0x14.
// Callees: CScriptBase::CScriptBase 0x00CB8110, CGameScriptInterface slot 87 RegisterTimer (+0x15c, through the
//   global interface 0x0143E8F8), CBaseClass::CBaseClass 0x0099A2D0 (CScriptThing base, CScriptThing vtable 0x01238C8C),
//   CCharString::CCharString() 0x0099E4B0 (the RegionNames array, an inline counted `dec ebx ; jne` loop).
// Layout (retail = PDB - 0x14): RelevantRegion +0x48, flags +0x4c..+0x58, Fighter1Timer +0x5c, Fighter2Timer +0x60,
//   SFighterOne +0x64, SFighterTwo +0x70, HitID..FightCount +0x7c..+0x88, flags +0x8c, AllowedHits +0x90,
//   flags +0x94..+0x98, Village +0x9c, PlayerLost +0xa8, CheerNumber +0xac, BooNumber +0xb0, RegionNames +0xb4.
// Unit: as in the original the constructor has an empty body and the class declares no destructor; the compiler writes ~CV_FisticuffsClubScript 0x00E8B750 and the
//   scalar deleting destructor 0x00E8B730 beside the class table. Classes and members from the shared headers.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#include "fable_string.h"
#include "engine/CGameScriptInterface.h"
extern CGameScriptInterfaceBase* pDSTGame;          // 0x0143E8F8
#include "engine/CTimer.h"
inline CTimer::CTimer() : TimerIndex(pDSTGame->RegisterTimer()) { }
inline CTimer::~CTimer() { pDSTGame->DeregisterTimer(TimerIndex); }
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
inline CScriptThing::CScriptThing() : CBaseClass(), PImp() { }
inline CScriptThing::~CScriptThing() { }
#include "engine/CV_FisticuffsClubScript.h"
NScript::CV_FisticuffsClubScript::CV_FisticuffsClubScript(CScriptDataBase* data, CGameScriptInterfaceBase& game)
    : CLevelScriptBase<CQ_SunnyvaleMasterData>(data, game)
{
}
