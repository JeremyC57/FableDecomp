#define FABLE_RETAIL_CQ_HANGINGTREEGOODSCRIPT_IMPLICIT_DTOR
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#include "engine/CGameScriptInterface.h"
extern CGameScriptInterfaceBase* pDSTGame;
#include "engine/CTimer.h"
inline CTimer::CTimer() : TimerIndex(pDSTGame->RegisterTimer()) { }
inline CTimer::~CTimer() { pDSTGame->DeregisterTimer(TimerIndex); }
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
inline CScriptThing::CScriptThing() : CBaseClass(), PImp() { }
inline CScriptThing::~CScriptThing() { }
#include "engine/CQ_HangingTreeGoodScript.h"
NScript::CQ_HangingTreeGoodScript::CQ_HangingTreeGoodScript(CScriptDataBase* data, CGameScriptInterfaceBase& game)
    : CLevelScriptBase<CQ_SunnyvaleMasterData>(data, game)
{
}
