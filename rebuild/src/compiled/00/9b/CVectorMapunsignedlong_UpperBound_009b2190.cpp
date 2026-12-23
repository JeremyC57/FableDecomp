// CVectorMap<unsigned long, CDefClassBase::CSubDefInfo >::UpperBound(const key&) -- binary search of the sorted 12-byte entries
// Leaf: ?UpperBound@?$CVectorMap@KVCSubDefInfo@CDefClassBase@@V?$CKeyPairCompareLess@KVCSubDefInfo@CDefClassBase@@@@@@QAEPAU?$pair@KVCSubDefInfo@CDefClassBase@@@std@@ABK@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009B2190, thiscall `ret 4`; the iterator is a plain pointer in eax.
// Identity: called by CParentDefClassBase::RemoveSubDef 0x009B0170 and the EraseFromKey body 0x009B5D70, both after the non-const LowerBound 0x009B20D0; FableWin.pdb holds the non-const UpperBound of this map.
// Model: the shared engine/CVectorMap.h and one explicit instantiation of the member (form of landed 0x008146A0).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CVECTORMAP_PODIUM_UPPERBOUND
#include "fable_string.h"
#include "engine/CDefClassBase.h"
#include "engine/CVectorMap.h"
template std::pair<unsigned long, CDefClassBase::CSubDefInfo >* CVectorMap<unsigned long, CDefClassBase::CSubDefInfo, CKeyPairCompareLess<unsigned long, CDefClassBase::CSubDefInfo> >::UpperBound(unsigned long const&);
