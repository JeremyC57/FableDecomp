// Inferred: the stored allocator forwards to _Construct in the original growth path.
#define FABLE_RETAIL_STLP_OAKVALE_CONSTRUCT_PASS33
// Leaf: ?Init@CQ_NewOakValeIntroScript@NScript@@UAEXXZ
// Flags: /O2 /Oy /W3 /Gr /d2vol6
// Inline-budget: reproduce the register_scripts Init body and its 42 push_back expansions.
// FableWin.pdb marks Init inline in register_scripts.obj.
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
// Inferred: R2 registration through the existing in-class Alloc. With /d2vol5 the body has only 1757 bytes.
#define FABLE_RETAIL_CQ_NEWOAKVALEINTROSCRIPT_ALLOC_DECLS
#define FABLE_RETAIL_CQ_NEWOAKVALEINTROSCRIPT_INIT_INLINE
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CTimer.h"

extern CGameScriptInterfaceBase* pDSTGame;

inline CTimer::CTimer() : TimerIndex(pDSTGame->RegisterTimer()) {}
inline CTimer::~CTimer() { pDSTGame->DeregisterTimer(TimerIndex); }
inline CTimer& CTimer::operator=(long time)
{
    pDSTGame->SetTimer(TimerIndex, time);
    return *this;
}

#include "engine/CQ_NewOakValeIntroScript.h"

namespace {
// Fidelity: scaffolding, not retail. Same Alloc anchor as its landed owner 00DBEF70.
typedef CScriptBase* (FABLE_FASTCALL *ScriptAllocFn)(CScriptDataBase*, CGameScriptInterfaceBase&);
ScriptAllocFn GetScriptAlloc() { return &NScript::CQ_NewOakValeIntroScript::Alloc; }
}
