// std::list<CQuestManager::CBoast, std::allocator<...> >::~list() -- STLport 4.6 list destructor, the base destructor inline: the out-of-line clear 0x004B8C00, then the
//   sentinel node freed (free 0x00BFEA14).
// Leaf: ??1?$list@VCBoast@CQuestManager@@V?$allocator@VCBoast@CQuestManager@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004BA590, 25-byte shape; unreferenced.
// Identity: the element type is the one of the callee, _List_base<CBoast>::clear 0x004B8C00 (Ego_r.pdb, FableWin.pdb). The twin with the same bytes is
//   0x004B9AF0. Order (EXTRA_RULES "~list / ~_List_base twins"): lower = ~_List_base, higher = ~list, as 0x004B9A40 / 0x004BA4C0 beside it.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#include "fable_string.h"
#include "engine/CQuestManager.h"
#include "stlport/fable_containers.h"

template std::list<CQuestManager::CBoast, std::allocator<CQuestManager::CBoast> >::~list();
