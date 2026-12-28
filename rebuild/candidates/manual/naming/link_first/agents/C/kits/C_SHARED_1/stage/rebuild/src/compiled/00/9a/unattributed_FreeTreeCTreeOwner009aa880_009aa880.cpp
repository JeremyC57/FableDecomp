// std::_Rb_tree of std::set<CWideString>::_M_erase(node) -- free a subtree without rebalancing
// Leaf: ?_M_erase@?$_Rb_tree@VCWideString@@V1@U?$_Identity@VCWideString@@@std@@U?$less@VCWideString@@@3@V?$allocator@VCWideString@@@3@@std@@AAEXPAU?$_Rb_tree_node@VCWideString@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009AA880.
// Identity: CBankFileManager::CreatedRetailBanks (+0x28, Ego_r.pdb): ~CBankFileManager 0x009A7B70 calls 0x009AA880 for it, which destroys a CWideString in each node.
#define FABLE_RETAIL_STLP_TREE_ERASE
#define FABLE_RETAIL_STLP_TREE_ERASE_BODY
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#include "fable_string.h"
#include "stlport/fable_map.h"

typedef CWideString Value;
typedef std::_Rb_tree<CWideString, Value, std::_Identity<Value>, std::less<CWideString>, std::allocator<Value> > Tree;
template void Tree::_M_erase(std::_Rb_tree_node<Value>*);
