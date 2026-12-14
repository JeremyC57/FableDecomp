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
