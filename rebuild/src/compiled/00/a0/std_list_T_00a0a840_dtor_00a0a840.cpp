// Leaf: ??1?$_List_base@VCMeshDataBankInfo@CMeshBankManager@@V?$allocator@VCMeshDataBankInfo@CMeshBankManager@@@std@@@std@@QAE@XZ
// std::list<T_00a0a840>::~list() -- STLport list destructor: clear the nodes (out-of-line _List_base::clear @ 0x00A0A720) then free the sentinel node
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A0A840, 25 bytes.
#define FABLE_RETAIL_CMESHBANKMANAGER_CTOR_DTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#include "engine/CMeshBankManager.h"

template std::_List_base<CMeshBankManager::CMeshDataBankInfo, std::allocator<CMeshBankManager::CMeshDataBankInfo> >::~_List_base();
