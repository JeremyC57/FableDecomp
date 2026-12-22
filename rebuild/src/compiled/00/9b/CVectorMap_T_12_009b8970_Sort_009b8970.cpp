// public: void __thiscall CVectorMap<unsigned long, class CDefClassBase::CSubDefInfo, class CKeyPairCompareLess<unsigned long, class CDefClassBase::CSubDefInfo>>::Sort(void)
// Leaf: ?Sort@?$CVectorMap@KVCSubDefInfo@CDefClassBase@@V?$CKeyPairCompareLess@KVCSubDefInfo@CDefClassBase@@@@@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009B8970; RELOCATION_MATCH.
// Name (PDB name set; NR1 name research, reviewed 2026-12-22): unconditional CVectorMap::Sort calling std::sort 0x009B84C0; T from CParentDefClassBase::RemoveSubDef 0x009B0170 (P2, landed) and AddSubDef 0x009B00D0 (P2); introsort
//   callee 0x009B7DD0 landed with pair<ulong,CSubDefInfo>; in a PDB name set.
//   Was the stand-in spelling ?Sort@CVectorMap_T_12_009b8970@@QAEXXZ.
// Model: the compile context of the landed row 0x009B00D0 (its preprocessor lines) and one explicit instantiation of the member from engine/CVectorMap.h
//   (LF23 cvmgen2; generated at aef4a587e3). No header is changed.
#define FABLE_RETAIL_CVECTORMAP_SORT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETCRC_INLINE
#define FABLE_RETAIL_CPARENTDEFCLASSBASE
#define FABLE_PDCB_TYPED_MEMBERS
#define FABLE_RETAIL_CDEFCLASSBASE_SUBDEFINFO_CTOR
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_CVECTORMAP_INSERT
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#include "engine/CDefString.h"
#include "engine/CVectorMap.h"
#include "engine/CParentDefClassBase.h"
#include "engine/CVectorMap.h"
template void CVectorMap<unsigned long, CDefClassBase::CSubDefInfo, CKeyPairCompareLess<unsigned long, CDefClassBase::CSubDefInfo> >::Sort();
