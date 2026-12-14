// STLport lower bound for the ordered stock map used by the trade menu.
// Flags: /Os
// Leaf: ?_M_lower_bound@?$_Rb_tree@JU?$pair@$$CBJJ@std@@U?$_Select1st@U?$pair@$$CBJJ@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJJ@std@@@2@@std@@ABEPAU_Rb_tree_node_base@2@ABJ@Z
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_BOUNDS_BODY_PASS22
#include "stlport/fable_map.h"
namespace std {
typedef pair<const long,long> TradeValue;
typedef _Rb_tree<long,TradeValue,_Select1st<TradeValue>,less<long>,allocator<TradeValue> > TradeTree;
template _Rb_tree_node_base* TradeTree::_M_lower_bound(const long&) const;
}
