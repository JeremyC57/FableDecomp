//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00cb7940 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?IsActiveThreadTerminating@CScriptBase@@QAE_NXZ
// Flags: /O2 /Oy /W3
// Ego_r 00C991C0, FableWin 0358A400. The debug call targets
// CASuspendableProcess::IsSuspendableProcessStopping at 02466B60.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CSpawnedFuncBase.h"
#include "engine/CScriptBase.h"

inline bool CASuspendableProcess::IsSuspendableProcessStopping() const
{
    return StopRunning;
}

bool CScriptBase::IsActiveThreadTerminating()
{
    if (!PActiveThread)
        return false;
    return PActiveThread->IsSuspendableProcessStopping();
}
