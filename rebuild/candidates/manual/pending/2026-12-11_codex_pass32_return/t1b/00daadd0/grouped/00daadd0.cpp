// Leaf: ?Init@CQ_NewOakValeIntroScript@NScript@@UAEXXZ
// Flags: /Gr /d2vol6 /Ireplay
// FableWin.pdb marks Init inline in register_scripts.obj. Its original script factory emits the vtable.
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CQ_NEWOAKVALEINTROSCRIPT_INIT_INLINE
#define FABLE_RETAIL_CQ_NEWOAKVALEINTROSCRIPT_ALLOC_DECLS
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CTimer.h"

extern CGameScriptInterfaceBase* pDSTGame;

inline CTimer& CTimer::operator=(long time)
{
    pDSTGame->SetTimer(TimerIndex, time);
    return *this;
}

#include "engine/CQ_NewOakValeIntroScript.h"

CScriptBase* FABLE_FASTCALL NScript::CQ_NewOakValeIntroScript::Alloc(
    CScriptDataBase* data, CGameScriptInterfaceBase& game)
{
    return new CQ_NewOakValeIntroScript(data, game);
}
