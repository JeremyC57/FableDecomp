// __thiscall std::_Rb_tree<class CCharString, struct std::pair<class CCharString const, class CBankFileManager::CBankInfo>, struct std::_Select1st<struct std::pair<class CCharString const, class CBankFileManager::CBankInfo>>, struct std::less<class CCharString>, class std::allocator<struct std::pair<class CCharString const, class CBankFileManager::CBankInfo>>>::~_Rb_tree<class CCharString, struct std::pair<class CCharString const, class CBankFileManager::CBankInfo>, struct std::_Select1st<struct std::pair<class CCharString const, class CBankFileManager::CBankInfo>>, struct std::less<class CCharString>, class std::allocator<struct std::pair<class CCharString const, class CBankFileManager::CBankInfo>>>(void)
// Leaf: ??1?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@VCBankInfo@CBankFileManager@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@VCBankInfo@CBankFileManager@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@VCBankInfo@CBankFileManager@@@std@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x009AB700
// Name: calls the landed _M_erase of this tree at 009aa7c0.
//   STLport members are in no PDB name set: descriptive, basis one-source:callee-tree 0x009AA7C0 + pair order. Was ??1CRetailTree_erase009aa7c0@@QAE@XZ.
// The body is stlport/fable_map.h's; _M_erase stays declared only, 0x009AA7C0 has its own row.
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#include "fable_compiler.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_LESS_INLINE
#define FABLE_RETAIL_CBASICSTRING_LESS_BODY
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_BOUNDS_BODY_PASS22
#define FABLE_RETAIL_CBANKFILEMANAGER
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "fable_retail_banks.h"
#include "stlport/fable_map.h"

template std::_Rb_tree<CCharString, std::pair<CCharString const, CBankFileManager::CBankInfo >, std::_Select1st<std::pair<CCharString const, CBankFileManager::CBankInfo > >, std::less<CCharString >, std::allocator<std::pair<CCharString const, CBankFileManager::CBankInfo > > >::~_Rb_tree();
