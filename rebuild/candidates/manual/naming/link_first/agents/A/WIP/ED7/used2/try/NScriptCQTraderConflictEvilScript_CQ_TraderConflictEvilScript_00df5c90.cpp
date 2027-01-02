#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CQ_TRADERCONFLICTEVILSCRIPT_CTOR
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#include "fable_string.h"
#include "engine/CQ_TraderConflictEvilScript.h"
#include "engine/CGameScriptInterface.h"
extern CGameScriptInterfaceBase* pDSTGame;
inline CTimer::CTimer() : TimerIndex(pDSTGame->RegisterTimer()) { }
NScript::CQ_TraderConflictEvilScript::CQ_TraderConflictEvilScript(CScriptDataBase* data, CGameScriptInterfaceBase& game)
    : CLevelScriptBase<CQ_SunnyvaleMasterData>(data, game)
{
}
