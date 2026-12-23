// std::vector<std::pair<unsigned long, CSkeletalMorphs::CEntry> >::_M_clear() -- STLport 4.6 _vector.h: the element needs no destructor, so only the block is freed
// Leaf: ?_M_clear@?$vector@U?$pair@KVCEntry@CSkeletalMorphs@@@std@@V?$allocator@U?$pair@KVCEntry@CSkeletalMorphs@@@std@@@2@@std@@IAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E740F, 14 bytes, thiscall; size TU
// Identity: its only caller is operator= 0x004E72C8 of this vector; CHeroMorphDef::operator= 0x004E6F0B calls it at +0x38, SkeletalMorphs (Ego_r.pdb), whose element of 12 bytes is copied as a word and two words.
// Callees: free 0x00BFEA14.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CSkeletalMorphs.h"
#pragma optimize("s", on)
template void std::vector<std::pair<unsigned long, CSkeletalMorphs::CEntry> >::_M_clear();
