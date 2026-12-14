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
