// STLport _Rb_tree::_M_create_node of the section descriptor map of CCodeSectionManager -- allocate a node and copy-construct its value
// Leaf: ?_M_create_node@?$_Rb_tree@KU?$pair@$$CBKUCSectionDesc@CCodeSectionManager@@@std@@U?$_Select1st@U?$pair@$$CBKUCSectionDesc@CCodeSectionManager@@@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKUCSectionDesc@CCodeSectionManager@@@std@@@2@@std@@IAEPAU?$_Rb_tree_node@U?$pair@$$CBKUCSectionDesc@CCodeSectionManager@@@std@@@2@ABU?$pair@$$CBKUCSectionDesc@CCodeSectionManager@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009F0DE0, 76 bytes (80 with padding), `ret 4`; 0x24-byte node.
// Callees: malloc 0x00BFEA0E, CCharString copy ctor 0x0099EC30 (ShortName, LongName). No left/right zeroing here (_M_insert does it).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_ITERATOR_TRAITS
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_STLP_TREE_CREATE_NODE_NOINLINE
#define FABLE_RETAIL_CCODESECTIONMANAGER_GETSECTIONDESC
#define FABLE_RETAIL_CCODESECTIONMANAGER_CSECTIONDESC_PUBLIC
#include "engine/CCodeSectionManager.h"
typedef std::pair<const unsigned long, CCodeSectionManager::CSectionDesc> TValue;
typedef std::_Rb_tree<unsigned long, TValue, std::_Select1st<TValue>, std::less<unsigned long>, std::allocator<TValue> > TTree;
template TTree::_Link_type TTree::_M_create_node(const TValue&);
