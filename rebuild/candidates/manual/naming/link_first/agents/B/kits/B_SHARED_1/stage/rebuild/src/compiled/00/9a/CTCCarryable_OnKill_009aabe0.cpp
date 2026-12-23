// std::_Rb_tree of std::map<CCharString, CBankFileManager::CBankInfo>::clear() -- STLport 4.6 _tree.h clear(): erase the tree, reset the header, zero the count
// Leaf: ?clear@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@VCBankInfo@CBankFileManager@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@VCBankInfo@CBankFileManager@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@VCBankInfo@CBankFileManager@@@std@@@3@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009AABE0; unreferenced in retail (no call, no data).
// Identity: it calls 0x009AA7C0, the _M_erase of the tree of std::map<CCharString, CBankFileManager::CBankInfo> (bound by landed 0x009A8170; the map of the bank file manager).
// Order (ORIG_OPEN/CLEAR_ORDER.md): the twin 0x009AB640 has the same body and the same callee. VC7.1 writes the callee first, and the two lie in
//   one unit: the lower one is the tree's clear, the higher one the container's. Best-guess name (descriptive_names.tsv line, basis
//   one-source:callee-tree).
// Was a shared stand-in name (CTCCarryable_OnKill).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_LESS_INLINE
#define FABLE_RETAIL_CBASICSTRING_LESS_BODY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CBANKFILEMANAGER
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY                  // 0x009AA7C0
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "fable_retail_banks.h"

typedef std::pair<const CCharString, CBankFileManager::CBankInfo> Value;
template void std::_Rb_tree<CCharString, Value, std::_Select1st<Value>, std::less<CCharString>, std::allocator<Value> >::clear();
