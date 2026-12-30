// CRetailList_StringRecord::clear() -- destroy every node's record (two CWideStrings and a CCharString after three plain words), free the node, re-link the head to itself
// Leaf: ?clear@?$_List_base@VCBoast@CQuestManager@@V?$allocator@VCBoast@CQuestManager@@@std@@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004B8C00, length 80 bytes.
// Callees: ~CWideString @ 0x0099B510 (twice: +0x1c then +0x18), ~CCharString @ 0x0099EAE0 (+0x14), free @ 0x00BFEA14. Shape: the landed CRetailList_CountedPointer::clear @ 0x00A80A20
// (cursor advanced before the old node is destroyed, the head re-read from `this` every iteration, `push esi` inside the non-empty path). The chunk label
// "CGuiControlTreePane::SortTreeRecursively" is a propagated STL label; the value type is reconstructed from the destructor calls.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CQUESTMANAGER_OBJECTIVE
#include "engine/CQuestManager.h"
template void std::_List_base<CQuestManager::CBoast, std::allocator<CQuestManager::CBoast> >::clear();
