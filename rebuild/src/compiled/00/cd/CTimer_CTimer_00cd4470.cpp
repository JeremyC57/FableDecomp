// Naming wave 18: the global stand-in g_pGameScriptInterface (0x0143E8F8) is pDSTGame, a CGameScriptInterfaceBase* (ESTABLISHED_SPELLINGS; the
//   virtual slots are the base interface's) -- name-only (the bytes are unchanged).
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   CTimer::~CTimer @ 0x00cd4470
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00cd4470 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??1CTimer@@QAE@XZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CTIMER_ORIGINAL_ACCESS
#include "fable_compiler.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CTimer.h"

extern CGameScriptInterfaceBase* pDSTGame;

inline CTimer::~CTimer()
{
    pDSTGame->DeregisterTimer(TimerIndex);
}

// Other script units also emit this inline destructor. Reference it without inlining.
namespace {
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
void DestroyTimer(CTimer& timer)
{
    timer.~CTimer();
}
#ifdef _MSC_VER
#pragma inline_depth()
#endif
}
