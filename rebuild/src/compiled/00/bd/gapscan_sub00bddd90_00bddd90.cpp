// CLocalDetailCacheMap::GetCachedObjectCount() -- the cached local-detail object count; 0 in the retail build
// Leaf: ?GetCachedObjectCount@CLocalDetailCacheMap@@QAEJXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BDDD90: `xor eax,eax ; ret` (thiscall, `this` unused: the counting is compiled out of the retail build).
// Name evidence: Ego_r.pdb 0x00A8F3A0 + FableWin.pdb 0x02E3B4A0 ?GetCachedObjectCount@CLocalDetailCacheMap@@QAEJXZ; retail symbol map tier P1
//   (ref: its caller CEngineLocalDetailGenerator::GetCachedObjectCount 0x00B59B00, same name in both PDBs). Was the shared made-up stand-in
//   `?Get@T@@QAEHXZ` (136 definers: group-1 collision).
// Class: engine/CLocalDetailCacheMap.h, opt-in FABLE_RETAIL_CLOCALDETAILCACHEMAP_GETCACHEDOBJECTCOUNT (declaration only).
#define FABLE_RETAIL_CLOCALDETAILCACHEMAP_GETCACHEDOBJECTCOUNT
#include "engine/CLocalDetailCacheMap.h"

long CLocalDetailCacheMap::GetCachedObjectCount()
{
    return 0;
}
