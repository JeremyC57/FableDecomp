// std::_Rb_tree::insert_unique(iterator position, const value_type& v) -- (map<CCharString, NBankFileManager::CContainedBank>) STLport 4.6 hinted unique insert over CCharString keys: the begin / end / interior hint cases, falling back on the unhinted insert_unique when the hint does not bracket v
// Leaf: ?insert_unique@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@VCContainedBank@NBankFileManager@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@VCContainedBank@NBankFileManager@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@VCContainedBank@NBankFileManager@@@std@@@3@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBVCCharString@@VCContainedBank@NBankFileManager@@@std@@U?$_Nonconst_traits@U?$pair@$$CBVCCharString@@VCContainedBank@NBankFileManager@@@std@@@2@@2@U32@ABU?$pair@$$CBVCCharString@@VCContainedBank@NBankFileManager@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009AB870, 668 bytes (+ int3 padding to 672), thiscall `ret 0Ch` (hidden iterator result,
//   position, v).
// Identity (proven): map<CCharString, NBankFileManager::CContainedBank>; evidence: its caller is the landed map<CCharString, NBankFileManager::CContainedBank>::operator[] 0x009AC530 (CRetailBank::ContainedBanks); its insert_unique(v) 0x009AB020 is agent951's proven map<CCharString, NBankFileManager::CContainedBank> one and its operator-- 0x009AA2D0 the landed iterator step of that map; _M_insert 0x009AAF70, operator++ 0x009A9820.
// Label: the manifest's "map_operator_square_bracket_CCharString_1" is descriptive (family H006: seven rows that differ only in their call displacements;
//   retail has no identical-code folding, so each address is one instantiation); this is STLport 4.6
//   `_Rb_tree::insert_unique(iterator, const value_type&)` with a CCharString key at node +0x10.
// Callees (this instantiation): insert_unique(v) @ 0x009AB020 (pair result through a hidden pointer), _M_insert @ 0x009AAF70,
//   iterator operator++ @ 0x009A9820 / operator-- @ 0x009AA2D0 (out of line, thiscall on the iterator); shared:
//   CBasicString<char>::operator< 0x00429950 and less<CCharString>::operator() 0x0042AAB3 (VC7.1 inlines the key compare at
//   five sites and calls the out-of-line copy at the other three).
// Model: stlport/fable_map.h over fable_string.h (was a row-local STLport / CCharString model with other copies of 0x00429950 and of the iterator steps).
// Inline-budget: FABLE_RETAIL_CCHARSTRING_FORCEINLINE_LESS (shared header) -- the key compare expanded at five sites and in 0x0042AAB3; without it OWN is 826 bytes.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_LESS_INLINE        // CCharString::operator< expanded over the string data
#define FABLE_RETAIL_CBASICSTRING_LESS_BODY         // CBasicString<char>::operator< = the body of its home 0x00429950
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_LESS
#define FABLE_RETAIL_STLP_LESS_CCHARSTRING_SIZE_BODY   // less<CCharString>::operator() 0x0042AAB3 is size code
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY   // 0x004294E2 is size code
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27   // 0x004292C0 is size code
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_DECL_ONLY   // insert_unique(const value_type&) is only called
#include "fable_string.h"
#include "stlport/fable_map.h"
namespace NBankFileManager {
class CContainedBank {                              // 20 bytes
public:
    unsigned long Words[5];
};
}

typedef std::pair<const CCharString, NBankFileManager::CContainedBank > TValue;
typedef std::_Rb_tree<CCharString, TValue, std::_Select1st<TValue>, std::less<CCharString>, std::allocator<TValue> > TTree;
template TTree::iterator TTree::insert_unique(iterator, const TValue&);
