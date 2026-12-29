// std::_Rb_tree::insert_unique(const value_type& v) -- (map<unsigned long, CSectionDesc>) STLport 4.6 unique insert: descend comparing keys (unsigned), step back once through the out-of-line operator-- unless at begin(), insert through _M_insert when the key is new; {iterator, inserted} through the hidden pointer
// Leaf: ?insert_unique@?$_Rb_tree@KU?$pair@$$CBKUCSectionDesc@CCodeSectionManager@@@std@@U?$_Select1st@U?$pair@$$CBKUCSectionDesc@CCodeSectionManager@@@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKUCSectionDesc@CCodeSectionManager@@@std@@@2@@std@@QAE?AU?$pair@U?$_Rb_tree_iterator@U?$pair@$$CBKUCSectionDesc@CCodeSectionManager@@@std@@U?$_Nonconst_traits@U?$pair@$$CBKUCSectionDesc@CCodeSectionManager@@@std@@@2@@std@@_N@2@ABU?$pair@$$CBKUCSectionDesc@CCodeSectionManager@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009F1040, 180 bytes, speed TU, thiscall `ret 8` (hidden pair result + value reference).
// Identity: map<unsigned long, CSectionDesc>; evidence: its only caller is the hinted insert_unique 0x009F1180, called by the landed map<unsigned long, CSectionDesc>::operator[] 0x009F1470 (CCodeSectionManager's section table)
//   Family G006 (11 byte-identical bodies, one COMDAT per container: retail has no identical-code folding). The manifest label
//   "RBTree_InsertIfNew" is propagated/behavioural. Text: stlport/fable_map.h.
// Callees: _Rb_tree_iterator::operator-- 0x009F0B50 (the copy of this instance, its own row), _M_insert(x, y, v, w) 0x009F0FA0.
// operator-- comes from stlport/fable_map.h under FABLE_RETAIL_STLP_TREE_DEC_OUTOFLINE: visible but __declspec(noinline), so it stays
// a call and VC7.1 homes the iterator in the dead argument slot.
#define FABLE_RETAIL_STLP_TREE_DEC_OUTOFLINE          // the iterator's operator-- 0x009F0B50, called out of line
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CCODESECTIONMANAGER_GETSECTIONDESC
#define FABLE_RETAIL_CCODESECTIONMANAGER_CSECTIONDESC_PUBLIC
#include "engine/CCodeSectionManager.h"
typedef std::pair<const unsigned long, CCodeSectionManager::CSectionDesc> TValue;
typedef std::_Rb_tree<unsigned long, TValue, std::_Select1st<TValue>, std::less<unsigned long>, std::allocator<TValue> > TTree;
template std::pair<TTree::iterator, bool> TTree::insert_unique(const TValue&);
