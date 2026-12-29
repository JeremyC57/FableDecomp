// public: void __thiscall std::vector<std::pair<unsigned long, CSoundPair>, std::allocator<std::pair<unsigned long, CSoundPair>>>::resize(unsigned int, std::pair<unsigned long, CSoundPair> const &)
// Leaf: ?resize@?$vector@U?$pair@KVCSoundPair@@@std@@V?$allocator@U?$pair@KVCSoundPair@@@std@@@2@@std@@QAEXIABU?$pair@KVCSoundPair@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004706F6.
// Identity: CSoundMap::TransferBinaryIn 0x0047042A calls it (0x00470498) on SoundMap.
// Callees: erase 0x0047073F, _M_fill_insert 0x00470778.
// Name: the STLport 4.6 form of this body on its real element types (no PDB name set lists this instance).
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CSoundPair.h"
#pragma optimize("s", on)
template <> std::pair<unsigned long, CSoundPair> * std::vector<std::pair<unsigned long, CSoundPair>, std::allocator<std::pair<unsigned long, CSoundPair> > >::erase(std::pair<unsigned long, CSoundPair> *, std::pair<unsigned long, CSoundPair> *);  // 0x0047073F
template void std::vector<std::pair<unsigned long, CSoundPair>, std::allocator<std::pair<unsigned long, CSoundPair> > >::resize(unsigned int, std::pair<unsigned long, CSoundPair> const &);
