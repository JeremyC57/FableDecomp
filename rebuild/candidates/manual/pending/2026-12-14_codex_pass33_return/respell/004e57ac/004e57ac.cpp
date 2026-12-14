// Leaf: ?_M_insert@?$_Rb_tree@W4EClothingSuitPart@@U?$pair@$$CBW4EClothingSuitPart@@J@std@@U?$_Select1st@U?$pair@$$CBW4EClothingSuitPart@@J@std@@@3@U?$less@W4EClothingSuitPart@@@3@V?$allocator@U?$pair@$$CBW4EClothingSuitPart@@J@std@@@3@@std@@AAE?AU?$_Rb_tree_iterator@U?$pair@$$CBW4EClothingSuitPart@@J@std@@U?$_Nonconst_traits@U?$pair@$$CBW4EClothingSuitPart@@J@std@@@2@@2@PAU_Rb_tree_node_base@2@0ABU?$pair@$$CBW4EClothingSuitPart@@J@2@0@Z
// Flags: /O2 /Oy /W3
#pragma optimize("s", on)
// Inline-budget: retail 004e55cf expands the placement construction of the suit-part pair.
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_QUICK_MENU_PAIR_CONSTRUCT_PASS27
#include "fable_compiler.h"
#include "engine/EClothingSuitPart.h"
#include "stlport/fable_map.h"

typedef EClothingSuitPart Part;
typedef std::pair<Part const,long> Entry;
typedef std::_Rb_tree_node_base Base;
typedef std::_Rb_tree<Part,Entry,std::_Select1st<Entry>,std::less<Part>,std::allocator<Entry> > Tree;

template Tree::iterator Tree::_M_insert(Base*, Base*, const Entry&, Base*);
