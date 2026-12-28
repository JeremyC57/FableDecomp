// std::_Rb_tree::_M_insert(x, y, value, hint) -- Link a new node and rebalance the tree.
// Leaf: ?_M_insert@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@VCUnprovenMapped_006f2110@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@VCUnprovenMapped_006f2110@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@VCUnprovenMapped_006f2110@@@std@@@3@@std@@AAE?AU?$_Rb_tree_iterator@U?$pair@$$CBVCCharString@@VCUnprovenMapped_006f2110@@@std@@U?$_Nonconst_traits@U?$pair@$$CBVCCharString@@VCUnprovenMapped_006f2110@@@std@@@2@@2@PAU_Rb_tree_node_base@2@0ABU?$pair@$$CBVCCharString@@VCUnprovenMapped_006f2110@@@2@0@Z
// Model: stlport/fable_map.h over fable_string.h (was a row-local STLport / CCharString model with other copies of 0x00429950 and of the iterator steps).
// Inline-budget: FABLE_RETAIL_CCHARSTRING_FORCEINLINE_LESS (shared header) -- the copy of less<CCharString>::operator() 0x0042AAB3 has the key compare
//   expanded as in Fable.exe; OWN is the same without it.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_LESS_INLINE        // CCharString::operator< expanded over the string data
#define FABLE_RETAIL_CBASICSTRING_LESS_BODY         // CBasicString<char>::operator< = the body of its home 0x00429950
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_LESS
#define FABLE_RETAIL_STLP_LESS_CCHARSTRING_SIZE_BODY   // less<CCharString>::operator() 0x0042AAB3 is size code
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_STLP_MAP
#include "fable_string.h"
#include "stlport/fable_map.h"
class CUnprovenMapped_006f2110 { public: unsigned int Bits; };

typedef std::pair<const CCharString, CUnprovenMapped_006f2110 > TValue;
typedef std::_Rb_tree<CCharString, TValue, std::_Select1st<TValue>, std::less<CCharString>, std::allocator<TValue> > TTree;
template TTree::iterator TTree::_M_insert(std::_Rb_tree_node_base*, std::_Rb_tree_node_base*, const TValue&, std::_Rb_tree_node_base*);
