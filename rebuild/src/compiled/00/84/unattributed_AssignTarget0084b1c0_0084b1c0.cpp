// CQuestManager::SetMostRecentValidUsedTarget(CThing*) -- sets PMostRecentValidUsedTarget (+0xa8) to the target through a temporary CIntelligentPointer<CThing>
// Leaf: ?SetMostRecentValidUsedTarget@CQuestManager@@QAEXPAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0084B1C0, oracle length 74 bytes.
// Form: an inline member, quest_manager.hpp line 333 (line records of FableWin.pdb).
// The temporary (class table 0x01238C6C) is made with the inlined constructor (base constructor 0x00A01B10, SetPItem 0x00A01B90), its item is
// read back with GetPItem 0x00A01B50 into the member, and it is destroyed with 0x00A01C10.
// Name and signature: FableWin.pdb. The class and its member come from the shared header.
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CQUESTMANAGER_SETMOSTRECENTVALIDUSEDTARGET
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CQuestManager.h"

inline void CQuestManager::SetMostRecentValidUsedTarget(CThing* target)
{
    PMostRecentValidUsedTarget = target;
}

namespace {
// Fidelity: scaffolding, not retail: takes the address of the inline member so that this object holds its copy (pick-any). Internal to this file, never called.
void (CQuestManager::* ReferenceSetMostRecentValidUsedTarget())(CThing*)
{
    return &CQuestManager::SetMostRecentValidUsedTarget;
}
}
