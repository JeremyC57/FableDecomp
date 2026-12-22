// CNavigatorQueueManager::RemoveNavigatorFromQueue(const CNavigatorBase&) -- erases the navigator's entries: Navigators.remove_if(CIsNavigator(navigator)), a tail jump to 0x00A16EB0
// Leaf: ?RemoveNavigatorFromQueue@CNavigatorQueueManager@@QAEXABVCNavigatorBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A155C0.
// Name: Ego_r.pdb 0x00B82AB0 (5 bytes, lib_navigator_manager.obj) + FableWin.pdb 0x031C9A70.
// Identity: it stands between AddNavigatorToQueue 0x00A154D0 and RemoveNavigationMap 0x00A155D0, in the code of lib_navigator_manager.obj. The five
//   callers (0x00A1A150, 0x00A1CB40, 0x00A1CC30, 0x00A1CEB0, 0x00A1E370) pass the queue manager (NavigationManager +0x2C) and the navigator. The list
//   instance's own forwarder is the separate 0x00A17090 (`jmp 0x00A16EB0`, no reference), among the STL copies. The predicate is one word, the
//   navigator's address, so the argument slot is reused.
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_REMOVE_IF_OUTOFLINE
#define FABLE_RETAIL_CNAVIGATORQUEUEMANAGER_REMOVE_DECL
#include "rebuild_abi.h"
#include "engine/CNavigatorQueueManager.h"

void CNavigatorQueueManager::RemoveNavigatorFromQueue(const CNavigatorBase& navigator)
{
    Navigators.remove_if(CIsNavigator(navigator));
}
