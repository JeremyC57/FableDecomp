// std::_Rb_tree<CCharString, std::pair<const CCharString, CCharString>, ...>::insert_unique(iterator position, const value_type& v) -- STLport 4.6 hinted unique insert over CCharString keys: the begin / end / interior hint cases, falling back on the unhinted insert_unique when the hint does not bracket v
// Leaf: ?insert_unique@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@V1@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@V1@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@V1@@std@@@3@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBVCCharString@@V1@@std@@U?$_Nonconst_traits@U?$pair@$$CBVCCharString@@V1@@std@@@2@@2@U32@ABU?$pair@$$CBVCCharString@@V1@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009abdb0, 668 bytes, thiscall, iterator result through the hidden pointer, `ret 0Ch`.
// Identity (proven): bound (reloc_bindings) as ?insert_unique@?$map@VCCharString@@V1@U?$less@VCCharString@@@std@@@std@@...@Z (a map stand-in for the tree member); its callers are the landed map<CCharString, CCharString>::operator[] 0x009AC700 and the map's insert 0x009AC3C0; its operator-- 0x009AA370 is bound ??F?$_Rb_tree_iterator@U?$pair@$$CBVCCharString@@V1@@std@@....
// Callees (this instantiation): insert_unique(v) 0x009AB3F0, _M_insert 0x009AB2F0, iterator operator++ 0x009A9860 / operator--
//   0x009AA370 (out of line); shared: CBasicString<char>::operator< 0x00429950 and less<CCharString>::operator() 0x0042AAB3.
// Shape (family L056): the landed hinted insert_unique 0x00516AF0 (family H006) verbatim -- CCharString::operator< inline
//   over the CBasicString<char>::operator< body of fable_string.h; only the mapped type differs.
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

typedef std::pair<const CCharString, CCharString > TValue;
typedef std::_Rb_tree<CCharString, TValue, std::_Select1st<TValue>, std::less<CCharString>, std::allocator<TValue> > TTree;
template TTree::iterator TTree::insert_unique(iterator, const TValue&);
