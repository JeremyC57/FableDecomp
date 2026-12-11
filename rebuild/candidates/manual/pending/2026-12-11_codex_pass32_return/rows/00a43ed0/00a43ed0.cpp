// Leaf: ?insert@?$vector@VCLipSyncDataBankEntry@@V?$allocator@VCLipSyncDataBankEntry@@@std@@@std@@QAEXPAVCLipSyncDataBankEntry@@IABV3@@Z
// Flags: /O2 /Oy /W3
// The STLport fill overload delegates to the separately emitted _M_fill_insert.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CLIPSYNCDATABANK_ENTRIES
#define FABLE_RETAIL_STLP_VECTOR_ORIGINAL_RESIZE_INSERT_CHAIN_PASS22
#define FABLE_RETAIL_STLP_VECTOR_FILL_INSERT_DECL_ONLY
#include "rebuild_abi.h"
#include "engine/CLipSyncDataBankEntry.h"
#include "stlport/fable_containers.h"

template void std::vector<CLipSyncDataBankEntry>::insert(
    iterator, size_type, const CLipSyncDataBankEntry&);
