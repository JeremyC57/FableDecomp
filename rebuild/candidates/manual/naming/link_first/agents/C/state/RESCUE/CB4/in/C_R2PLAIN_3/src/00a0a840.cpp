// std::_List_base<CMeshBankManager::CMeshDataBankInfo>::~_List_base() -- STLport 4.6 _list.h: clear the nodes (out-of-line clear @ 0x00A0A720), then free the sentinel node
// Leaf: ??1?$_List_base@VCMeshDataBankInfo@CMeshBankManager@@V?$allocator@VCMeshDataBankInfo@CMeshBankManager@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A0A840, 25 bytes; unreferenced in retail (no call, no data).
// Identity: it calls 0x00A0A720, _List_base<CMeshBankManager::CMeshDataBankInfo>::clear. The twin 0x00A0A880 has the same body: the lower one is
//   ~_List_base, the higher one ~list, as in 0x00442330 / 0x00443290 (descriptive_names.tsv line).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE                  // 0x00A0A720
#define FABLE_RETAIL_CMESHBANKMANAGER_CTOR_DTOR
#include "engine/CMeshBankManager.h"
#include "engine/CMeshDataBank.h"

template std::_List_base<CMeshBankManager::CMeshDataBankInfo, std::allocator<CMeshBankManager::CMeshDataBankInfo> >::~_List_base();
