// std::_List_base<CQuestManager::CBoast, std::allocator<...> >::clear() -- STLport 4.6 _list.h: destroys and frees every node, then links the
//   sentinel node to itself.
// Leaf: ?clear@?$_List_base@VCBoast@CQuestManager@@V?$allocator@VCBoast@CQuestManager@@@std@@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004B8C00, length 80 bytes.
// Name: Ego_r.pdb (0x004BDA60) and FableWin.pdb (0x01C63210) have ?clear@?$list@VCBoast@CQuestManager@@V?$allocator@VCBoast@CQuestManager@@@std@@@std@@QAEXXZ; in STLport
//   the body stands in the base _List_base, as in the landed rows of the other lists of this file (0x004B8050, 0x004B9DA0).
// Element: ID, Cost, Reward, ScriptName +0xC, Text +0x10, Title +0x14 of CBoast; the implicit ~CBoast is expanded
//   (~CWideString 0x0099B510 twice, ~CCharString 0x0099EAE0). Callers: RemoveAllBoasts 0x004AFF80, GetBoastsForScript 0x004B19F0.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_STLP_LIST
#include "fable_string.h"
#include "engine/CQuestManager.h"
#include "stlport/fable_containers.h"

template void std::_List_base<CQuestManager::CBoast, std::allocator<CQuestManager::CBoast> >::clear();
