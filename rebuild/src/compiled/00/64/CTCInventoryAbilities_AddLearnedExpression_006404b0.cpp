// CEngineManager::RemoveEngine(CIEngine& engine) -- take one engine out of the manager's list
// Leaf: ?RemoveEngine@CEngineManager@@QAEXAAVCIEngine@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006404B0, 24 bytes, `ret 4`.
// Name: Ego_r.pdb (0x005A57A0) and FableWin.pdb ?RemoveEngine@CEngineManager@@QAEXAAVCIEngine@@@Z. It stands directly before AddEngine 0x006404D0;
//   its callers are CDisplayEngine::UninitEngine 0x004354A0 and ~CDisplayEngine 0x004354C0. Was the propagated label AddLearnedExpression.
// Callee: list<CIEngine*>::remove 0x006405B0, out of line, on Engines (+4); the address of the engine is a temporary in the argument's slot.
#define FABLE_RETAIL_STLP_LIST_REMOVE_DECL
#define FABLE_RETAIL_CENGINEMANAGER_REMOVEENGINE
#include "engine/CEngineManager.h"

void CEngineManager::RemoveEngine(CIEngine& engine)
{
    Engines.remove(&engine);
}
