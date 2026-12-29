// STLport _Rb_tree::_M_insert of the section descriptor map of CCodeSectionManager (Ego_r.pdb member SectionDesc: map<unsigned long, CCodeSectionManager::CSectionDesc>)
// Leaf: ?_M_insert@?$_Rb_tree@KU?$pair@$$CBKUCSectionDesc@CCodeSectionManager@@@std@@U?$_Select1st@U?$pair@$$CBKUCSectionDesc@CCodeSectionManager@@@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKUCSectionDesc@CCodeSectionManager@@@std@@@2@@std@@AAE?AU?$_Rb_tree_iterator@U?$pair@$$CBKUCSectionDesc@CCodeSectionManager@@@std@@U?$_Nonconst_traits@U?$pair@$$CBKUCSectionDesc@CCodeSectionManager@@@std@@@2@@2@PAU_Rb_tree_node_base@2@0ABU?$pair@$$CBKUCSectionDesc@CCodeSectionManager@@@2@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009F0FA0, 153 bytes (160 with padding), `ret 14h` (hidden iterator result, x, y,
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
template TTree::iterator TTree::_M_insert(std::_Rb_tree_node_base*, std::_Rb_tree_node_base*, const TValue&, std::_Rb_tree_node_base*);
