// std::allocator<CHeroMarriageInfo>::allocate(unsigned int n, const void*) -- room for n marriages, no block for 0
// Leaf: ?allocate@?$allocator@VCHeroMarriageInfo@@@std@@QAEPAVCHeroMarriageInfo@@IPBX@Z
// Name: no PDB lists this instance; the STLport 4.6 name on the proven types. Retail: Fable.exe (TLC, VC7.1) @ 0x0057EFF0, 28 bytes.
// The callers 0x0057F8A7, 0x0058044A and 0x005806DF give the element type.
#include "stlport/fable_containers.h"
#include "engine/CHeroMarriageInfo.h"
#pragma optimize("s", on)

template CHeroMarriageInfo* std::allocator<CHeroMarriageInfo>::allocate(unsigned int, const void*);
