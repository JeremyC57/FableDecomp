// Leaf: ??_GCQ_BountyHuntScript@NScript@@UAEPAXI@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CQ_BOUNTYHUNTSCRIPT_IMPLICIT_DTOR_PASS33
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#include "engine/CQ_BountyHuntScript.h"

#include "engine/CGameScriptInterfaceBase.h"
extern CGameScriptInterfaceBase* pDSTGame;
inline CTimer::CTimer() : TimerIndex(pDSTGame->RegisterTimer()) {}

inline NScript::CQ_BountyHuntScript::CQ_BountyHuntScript(CScriptDataBase* data, CGameScriptInterfaceBase& game)
    : CLevelScriptBase<CQ_SunnyvaleMasterData>(data, game)
{
}

namespace {
// Fidelity: scaffolding, not retail. Instantiate the class to emit its vtable.
CScriptBase* NewBountyHuntScript(CScriptDataBase* data, CGameScriptInterfaceBase& game)
{
    return new NScript::CQ_BountyHuntScript(data, game);
}
}
