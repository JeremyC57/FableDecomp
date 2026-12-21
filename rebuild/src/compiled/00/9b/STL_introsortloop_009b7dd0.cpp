// std::__introsort_loop(first, last, value_type*, depth_limit, comp) -- STLport 4.6 introsort over the sub-def info map's elements: partition around the median of three until 16 or fewer remain, falling back to __partial_sort at depth 0
// Flags: /Gr
// Leaf: ??$__introsort_loop@PAU?$pair@KVCSubDefInfo@CDefClassBase@@@std@@U12@HV?$CKeyPairCompareLess@KVCSubDefInfo@CDefClassBase@@@@@std@@YIXPAU?$pair@KVCSubDefInfo@CDefClassBase@@@0@00HV?$CKeyPairCompareLess@KVCSubDefInfo@CDefClassBase@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009B7DD0, /Gr __fastcall (first ecx, last edx; the (T*)0, depth and comp pushed), `ret 0Ch`.
//   Callees: __unguarded_partition 0x009B3800, itself (0x009B7E83), __partial_sort 0x009B6AD0. Called from sort 0x009B84C0.
// Identity: the 12-byte element with the unsigned key at +0 and an 8-byte payload, compared on the key by a 4-byte comparator, is
//   pair<unsigned long, CDefClassBase::CSubDefInfo> under CKeyPairCompareLess (its callees 0x009B3800 / 0x009B6AD0 are that instance).
//   STLport spelling, in no PDB name set (both PDBs are Dinkumware builds).
// Port (B_SUBDEFSORT_1): the row-local FableSort_009b7dd0 model (pair<unsigned int, pair<unsigned int, unsigned int> >, a local
//   comparator) is replaced by stlport/fable_containers.h (FABLE_RETAIL_STLP_INTROSORT_LOOP, the opt-in of the landed 0x006A3E00:
//   __median inline, __unguarded_partition / __partial_sort declared out of line) over engine/CVectorMap.h + engine/CDefClassBase.h.
#define FABLE_RETAIL_STLP_INTROSORT_LOOP
#include "stlport/fable_containers.h"
#include "engine/CVectorMap.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CDefClassBase.h"

typedef std::pair<unsigned long, CDefClassBase::CSubDefInfo> Element;
typedef CKeyPairCompareLess<unsigned long, CDefClassBase::CSubDefInfo> Compare;
template void FABLE_STLP_FASTCALL std::__introsort_loop(Element*, Element*, Element*, int, Compare);
