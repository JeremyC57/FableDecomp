// std::__copy_backward<pair<unsigned long, CDefClassBase::CSubDefInfo>*, pair<...>*, int>(first, last, result, const random_access_iterator_tag&, int*) -- STLport counted backward copy of 12-byte sub-def pairs, returns the moved-back result
// Leaf: ??$__copy_backward@PAU?$pair@KVCSubDefInfo@CDefClassBase@@@std@@PAU12@H@std@@YIPAU?$pair@KVCSubDefInfo@CDefClassBase@@@0@PAU10@00ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009B18E0, oracle length 76 bytes, /Gr `__fastcall` (first in ecx, last in edx, result + the
//   tag reference + the (int*)0 distance on the stack, `ret 0Ch`).
// Identity: called by vector<pair<unsigned long, CDefClassBase::CSubDefInfo> >::_M_range_insert<pair*> 0x009B5310 (the in-place tail
//   shift, 0x009B53AD) and by the sub-def map sort's insertion sort 0x009B5670 / heap adjust 0x009B2F30 (pair<unsigned long, CSubDefInfo>
//   under CKeyPairCompareLess); /OPT:NOICF keeps one function per instance, so this is the pair<.., CSubDefInfo> instance (the old
//   SElement12 element was descriptive). STLport 4.6 _algobase.h names it __copy_backward (random-access overload).
// Body: `for (_Distance n = last - first; n > 0; --n) *--result = *--last; return result;` (stlport/fable_containers.h,
//   FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD + FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE).
#include "rebuild_abi.h"
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CDefClassBase.h"
typedef std::pair<unsigned long, CDefClassBase::CSubDefInfo> TSubDefPair;
template TSubDefPair* __fastcall std::__copy_backward<TSubDefPair*, TSubDefPair*, int>(TSubDefPair*, TSubDefPair*, TSubDefPair*, const std::random_access_iterator_tag&, int*);
