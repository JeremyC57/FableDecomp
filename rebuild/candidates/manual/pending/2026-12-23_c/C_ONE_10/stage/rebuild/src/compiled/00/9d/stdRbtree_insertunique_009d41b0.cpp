// std::_Rb_tree::insert_unique(const value_type& v) -- (map<CCharString, vector<unsigned long> >) STLport unique insert over CCharString keys: walk from the root to the insertion parent, step the candidate back once when the last turn was left (unless it is the leftmost), insert unless the candidate's key equals v's; pair<iterator, bool> through the hidden pointer
// Leaf: ?insert_unique@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@V?$CArray@K@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@V?$CArray@K@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@V?$CArray@K@@@std@@@3@@std@@QAE?AU?$pair@U?$_Rb_tree_iterator@U?$pair@$$CBVCCharString@@V?$CArray@K@@@std@@U?$_Nonconst_traits@U?$pair@$$CBVCCharString@@V?$CArray@K@@@std@@@2@@std@@_N@2@ABU?$pair@$$CBVCCharString@@V?$CArray@K@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009D41B0, 256 bytes, thiscall, `ret 8` (hidden pair<iterator, bool>
//   result pointer and &v).
// Identity: map<CCharString, vector<unsigned long> > -- proven; evidence: its caller is the hinted insert_unique 0x009D4380 of the landed map<CCharString, vector<unsigned long> >::operator[] 0x009D4810 (CBankFile::WriteSymbolFile), and its _M_insert 0x009D40B0 allocates 0x20-byte nodes and copies the value with the vector<unsigned long> copy constructor 0x00535470.
// Label: the manifest's "CStringMap::Insert" is propagated across byte-identical bodies; this is STLport 4.6
//   `_Rb_tree::insert_unique(const value_type&)`.
// Callees: CBasicString<char>::operator< @ 0x00429950 (same-TU noinline body, behind the inline CCharString::operator<:
//   equal data pointers -> false, null this -> true, null other -> false), this tree's _M_insert(x, y, v, w) @ 0x009D40B0
//   and its iterator's operator--() @ 0x009D23A0 (own COMDATs, declared only).
// Shape: STLport 4.6 _tree.c verbatim; the begin() branch inserts with `_M_insert(y, y, v)`, the other with
//   `_M_insert(x, y, v)`; pair and iterator have user constructors (hidden-pointer return, iterator copied in place).
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_CBASICSTRING_LESS_BODY
#define FABLE_RETAIL_STLP_TREE_DEC_OUTOFLINE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_LESS_INLINE
#define FABLE_RETAIL_STLP_VECTOR
#include "engine/CArray.h"
#include "fable_string.h"
#include "stlport/fable_map.h"
typedef std::pair<const CCharString, CArray<unsigned long> > TEntry;
typedef std::_Rb_tree<CCharString, TEntry, std::_Select1st<TEntry>, std::less<CCharString >, std::allocator<TEntry> > TTree;
template std::pair<TTree::iterator, bool> TTree::insert_unique(const TEntry&);
