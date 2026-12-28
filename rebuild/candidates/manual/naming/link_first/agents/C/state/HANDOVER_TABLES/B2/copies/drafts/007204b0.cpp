// std::_Rb_tree::insert_unique(const value_type& __v) -- (map<CCharString, std::pair<long, CDateAndTime>>) STLport unique insert: descend comparing CCharString keys, then insert unless the predecessor's key equals __v's; returns (iterator, inserted)
// Leaf: ?insert_unique@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@U?$pair@JVCDateAndTime@@@std@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@U?$pair@JVCDateAndTime@@@std@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@U?$pair@JVCDateAndTime@@@std@@@std@@@3@@std@@QAE?AU?$pair@U?$_Rb_tree_iterator@U?$pair@$$CBVCCharString@@U?$pair@JVCDateAndTime@@@std@@@std@@U?$_Nonconst_traits@U?$pair@$$CBVCCharString@@U?$pair@JVCDateAndTime@@@std@@@std@@@2@@std@@_N@2@ABU?$pair@$$CBVCCharString@@U?$pair@JVCDateAndTime@@@std@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007204B0, 254 bytes, thiscall, pair<iterator, bool> through the hidden pointer, `ret 8`.
// Identity (proven): bound ?insert_unique@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@U?$pair@JVCDateAndTime@@@std@@@std@@... (reloc_bindings); its _M_insert 0x007203A0 and iterator operator-- 0x0071F290 are landed as map<CCharString, pair<long, CDateAndTime> >'s (Ego_r.pdb CTCHeroMorph::CustomToBankIndex).
// Callees: CBasicString<char>::operator< 0x00429950 (CCharString::operator< inline), _Rb_tree::_M_insert 0x007203A0,
//   _Rb_tree_iterator::operator-- 0x0071F290.
// Shape (family M197, representative 0x00696B70): STLport 4.6 _tree.c `insert_unique(const value_type&)` verbatim over the
//   landed CCharString-key tree model (the hinted insert_unique 0x00756790): CCharString::operator< inline (equal blocks false,
//   null this true, null other false, else the CBasicString compare 0x00429950); the iterator's operator-- is
//   called. Speed TU.
// Model: stlport/fable_map.h over fable_string.h (was a row-local STLport / CCharString model with other copies of 0x00429950 and of the iterator steps).
// Inline-budget: FABLE_RETAIL_CCHARSTRING_FORCEINLINE_LESS (shared header) -- the copy of less<CCharString>::operator() 0x0042AAB3 has the key compare
//   expanded as in Fable.exe; OWN is the same without it.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_LESS_INLINE        // CCharString::operator< expanded over the string data
#define FABLE_RETAIL_CBASICSTRING_LESS_BODY         // CBasicString<char>::operator< = the body of its home 0x00429950
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_LESS
#define FABLE_RETAIL_STLP_LESS_CCHARSTRING_SIZE_BODY   // less<CCharString>::operator() 0x0042AAB3 is size code
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY   // 0x004294E2 is size code
#define FABLE_RETAIL_STLP_MAP
#include "fable_string.h"
#include "stlport/fable_map.h"
class CDateAndTime {                                       // Ego_r.pdb, 28 bytes
public:
    long Year;
    unsigned long Month;
    unsigned long Day;
    unsigned long Hour;
    unsigned long Minute;
    unsigned long Second;
    unsigned long Millisecond;
};

typedef std::pair<const CCharString, std::pair<long, CDateAndTime> > TValue;
typedef std::_Rb_tree<CCharString, TValue, std::_Select1st<TValue>, std::less<CCharString>, std::allocator<TValue> > TTree;
template std::pair<TTree::iterator, bool> TTree::insert_unique(const TValue&);
