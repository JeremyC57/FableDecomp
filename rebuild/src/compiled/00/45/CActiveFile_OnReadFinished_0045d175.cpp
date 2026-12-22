// std::vector<std::pair<unsigned long, CSoundPair> >::_M_clear() -- STLport 4.6 _vector.h: the element needs no destructor, so only the block is freed
// Leaf: ?_M_clear@?$vector@U?$pair@KVCSoundPair@@@std@@V?$allocator@U?$pair@KVCSoundPair@@@std@@@2@@std@@IAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0045D175, 14 bytes, thiscall; size TU
// Identity: its only caller is operator= 0x0045CFDE of this vector, which CSoundMap::operator= 0x0045CFAD calls for SoundMap (Ego_r.pdb CVectorMap<unsigned long, CSoundPair>).
// Callees: free 0x00BFEA14.
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CSoundPair.h"
#pragma optimize("s", on)
template void std::vector<std::pair<unsigned long, CSoundPair> >::_M_clear();
