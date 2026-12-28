// std::_Rb_tree of std::set<CWideString>::clear() -- erase every node, reset the header, zero the count
// Leaf: ?clear@?$_Rb_tree@VCWideString@@V1@U?$_Identity@VCWideString@@@std@@U?$less@VCWideString@@@3@V?$allocator@VCWideString@@@3@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009AAD20.
// Identity: CBankFileManager::CreatedRetailBanks (+0x28, Ego_r.pdb): ~CBankFileManager 0x009A7B70 calls 0x009AA880 for it, which destroys a CWideString in each node.
// Order: the only clear() over this _M_erase; a unit that only destroys the container has the tree's clear and no clear of the container.
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY                  // 0x009AA880
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#include "fable_string.h"
#include "stlport/fable_map.h"

typedef CWideString Value;
typedef std::_Rb_tree<CWideString, Value, std::_Identity<Value>, std::less<CWideString>, std::allocator<Value> > Tree;
template void Tree::clear();
