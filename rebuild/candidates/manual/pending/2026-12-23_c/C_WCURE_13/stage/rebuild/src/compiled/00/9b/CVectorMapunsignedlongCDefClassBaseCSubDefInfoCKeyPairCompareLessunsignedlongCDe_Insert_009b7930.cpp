// CVectorMap<unsigned long, CDefClassBase::CSubDefInfo, CKeyPairCompareLess<unsigned long, CDefClassBase::CSubDefInfo> >::Insert(const unsigned long& key, const CDefClassBase::CSubDefInfo& value) -- append (key, value) and mark the map unsorted
// Leaf: ?Insert@?$CVectorMap@KVCSubDefInfo@CDefClassBase@@V?$CKeyPairCompareLess@KVCSubDefInfo@CDefClassBase@@@@@@QAEXABKABVCSubDefInfo@CDefClassBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009b7930, 114 bytes, thiscall `ret 8`.
// Identity (proven): its grow callee 0x009B60D0 is vector<pair<unsigned long, CDefClassBase::CSubDefInfo> >::_M_insert_overflow (family L072); FableWin.pdb's name set holds ?Insert@?$CVectorMap@KVCSubDefInfo@CDefClassBase@@...@@QAEXABKABVCSubDefInfo@CDefClassBase@@@Z (CParentDefClassBase::SubDefInfoMap); no direct caller.
// Callee: vector<pair<unsigned long, CDefClassBase::CSubDefInfo> >::_M_insert_overflow(pos, x, __false_type, 1, true) 0x009B60D0.
// Body: `Data.push_back(value_type(key, value)); Dirty = true;` -- the pair temporary is built in the frame and placement-copied
//   from registers (pair's user copy constructor, placement new's null test); the grow arm passes it to _M_insert_overflow
//   with the tag homed on an argument slot; Dirty (+0xD) is set on both arms.
// Shape (family L073): engine/CVectorMap.h with the STLport bodies of stlport/fable_containers.h in sight, equal to 0x009B60D0 / 0x009B2550
//   (with only a declaration VC7.1 spills the pair temporary and reloads it instead of keeping it in ecx/edx/edi).
// Layout (retail CVectorMap 0x10): CArray<pair<K, V> > Data +0 (STLport vector), the empty comparator +0xC, Dirty +0xD.
#include "rebuild_abi.h"
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_CVECTORMAP_INSERT_VALUE_TYPE
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CDefClassBase.h"
#include "engine/CVectorMap.h"

template void CVectorMap<unsigned long, CDefClassBase::CSubDefInfo>::Insert(const unsigned long&, const CDefClassBase::CSubDefInfo&);
