// std::vector<unsigned __int64>::clear() -- erase(begin(), end())
// Leaf: ?clear@?$vector@_KV?$allocator@_K@std@@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00616C30, 41 bytes, thiscall, plain `ret`.
// Identity: in the PDB name sets (Ego_r.pdb, FableWin.pdb). Its one caller is CPersistContext::TransferVector<unsigned __int64> 0x006192F0 (reset mode).
// Callees: memmove 0x00BFEAE6.
// Body: the STLport 4.6 text of the shared model stlport/fable_containers.h, explicitly instantiated; same bytes as the earlier local model.
// Naming (GEN5, 2026-12-21, hand kit 1): the self was the stand-in ?clear@CRetailVector_Unsigned64_00616c30@@QAEXXZ.
#define FABLE_RETAIL_STLP_VECTOR
#include "stlport/fable_containers.h"

template void std::vector<unsigned __int64>::clear();
