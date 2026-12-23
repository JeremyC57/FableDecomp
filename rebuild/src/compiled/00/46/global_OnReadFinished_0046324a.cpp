// std::vector<std::pair<EReactionSpeechType, long> >::_M_clear() -- STLport 4.6 _vector.h: the element needs no destructor, so only the block is freed
// Leaf: ?_M_clear@?$vector@U?$pair@W4EReactionSpeechType@@J@std@@V?$allocator@U?$pair@W4EReactionSpeechType@@J@std@@@2@@std@@IAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0046324A, 14 bytes, thiscall; size TU
// Identity: its only caller is operator= 0x00463169 of this vector; CSimVoice::operator= 0x0046313E calls it for the map Voices (Ego_r.pdb).
// Callees: free 0x00BFEA14.
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/EReactionSpeechType.h"
#pragma optimize("s", on)
template void std::vector<std::pair<EReactionSpeechType, long> >::_M_clear();
