// std::vector<CDegradableInfo>::_M_clear() -- STLport 4.6 _vector.h: the element needs no destructor, so only the block is freed
// Leaf: ?_M_clear@?$vector@VCDegradableInfo@@V?$allocator@VCDegradableInfo@@@std@@@std@@IAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004545CA, 14 bytes, thiscall; size TU
// Identity: its only caller is operator= 0x00454467 of this vector; CDegradableDef::operator= 0x00454434 calls it for Degradations (Ego_r.pdb).
// Callees: free 0x00BFEA14.
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CDegradableInfo.h"
#pragma optimize("s", on)
template void std::vector<CDegradableInfo>::_M_clear();
