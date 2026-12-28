// std::_Rb_tree::insert_unique(iterator position, const value_type& v) -- (map<CCharString, pair<long, CDateAndTime> >) STLport 4.6 hinted unique insert over CCharString keys: the begin / end / interior hint cases, falling back on the unhinted insert_unique when the hint does not bracket v
// Leaf: ?insert_unique@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@U?$pair@JVCDateAndTime@@@std@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@U?$pair@JVCDateAndTime@@@std@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@U?$pair@JVCDateAndTime@@@std@@@std@@@3@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBVCCharString@@U?$pair@JVCDateAndTime@@@std@@@std@@U?$_Nonconst_traits@U?$pair@$$CBVCCharString@@U?$pair@JVCDateAndTime@@@std@@@std@@@2@@2@U32@ABU?$pair@$$CBVCCharString@@U?$pair@JVCDateAndTime@@@std@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00720960, 668 bytes (+ int3 padding to 672), thiscall `ret 0Ch` (hidden iterator result,
//   position, v).
// Identity (proven): map<CCharString, pair<long, CDateAndTime> >; evidence: its callers are the landed map<CCharString, pair<long, CDateAndTime> >::operator[] 0x00721640 (CTCHeroMorph::UpdateTattoos; Ego_r.pdb CTCHeroMorph::CustomToBankIndex) and 0x00720E80; its _M_insert 0x007203A0 and operator++ 0x0071F250 / operator-- 0x0071F290 are the landed map<CCharString, pair<long, CDateAndTime> > members; insert_unique(v) is 0x007204B0.
// Label: the manifest's "StringMap_Insert_OrFind" is descriptive (family H006: seven rows that differ only in their call displacements;
//   retail has no identical-code folding, so each address is one instantiation); this is STLport 4.6
//   `_Rb_tree::insert_unique(iterator, const value_type&)` with a CCharString key at node +0x10.
// Callees (this instantiation): insert_unique(v) @ 0x007204B0 (pair result through a hidden pointer), _M_insert @ 0x007203A0,
//   iterator operator++ @ 0x0071F250 / operator-- @ 0x0071F290 (out of line, thiscall on the iterator); shared:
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
template TTree::iterator TTree::insert_unique(iterator, const TValue&);
