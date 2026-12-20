// std::__copy<pair<unsigned long, CDefClassBase::CSubDefInfo>*, pair<...>*, int>(first, last, result, const random_access_iterator_tag&, int*) -- STLport counted forward copy of 12-byte sub-def pairs, returns the advanced result
// Leaf: ??$__copy@PAU?$pair@KVCSubDefInfo@CDefClassBase@@@std@@PAU12@H@std@@YIPAU?$pair@KVCSubDefInfo@CDefClassBase@@@0@PAU10@00ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009B1620, oracle length 74 bytes, /Gr `__fastcall` (first in ecx, last in edx, result + the
//   tag reference + the (int*)0 distance on the stack, `ret 0Ch`).
// Identity: called by vector<pair<unsigned long, CDefClassBase::CSubDefInfo> >::_M_range_insert<pair*> 0x009B5310 (copy(first, last,
//   position) at 0x009B53C2 / 0x009B5435) and by CArray<pair<unsigned long, CSubDefInfo> >::DeallocateMemory 0x009B5F30 (Ego_r.pdb
//   0x00B0D4A0 / FableWin.pdb 0x03068660; its clear() = erase(begin(), end()) at 0x009B5F5B), and by the sub-def map's other erase
//   sites (RemoveSubDef 0x009B0170, 0x009B01D1); /OPT:NOICF keeps one function per instance, so this is the pair<.., CSubDefInfo>
//   instance (the old SElement12 element was descriptive). STLport 4.6 _algobase.h names it __copy (random-access overload).
// Body: `for (_Distance n = last - first; n > 0; --n) { *result = *first; ++first; ++result; } return result;` -- the signed count
//   by the 0x2AAAAAAB reciprocal, the 12-byte assignment as a block move (stlport/fable_containers.h, FABLE_RETAIL_STLP_COPY_NOINLINE).
#include "rebuild_abi.h"
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CDefClassBase.h"
typedef std::pair<unsigned long, CDefClassBase::CSubDefInfo> TSubDefPair;
template TSubDefPair* __fastcall std::__copy<TSubDefPair*, TSubDefPair*, int>(TSubDefPair*, TSubDefPair*, TSubDefPair*, const std::random_access_iterator_tag&, int*);
