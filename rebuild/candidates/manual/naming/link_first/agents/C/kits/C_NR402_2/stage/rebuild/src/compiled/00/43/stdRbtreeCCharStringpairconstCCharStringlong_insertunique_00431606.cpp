// Leaf: ?insert_unique@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@J@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@J@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@J@std@@@3@@std@@QAE?AU?$pair@U?$_Rb_tree_iterator@U?$pair@$$CBVCCharString@@J@std@@U?$_Nonconst_traits@U?$pair@$$CBVCCharString@@J@std@@@2@@std@@_N@2@ABU?$pair@$$CBVCCharString@@J@2@@Z
// std::_Rb_tree<CCharString, std::pair<CCharString const, long>, ..>::insert_unique(std::pair<CCharString const, long> const&) -- insert into the tree of std::map<CCharString, long>: walk down by the key, step back once, link a new node only when the key is new
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00431606, length 201 bytes, `ret 8` (__fastcall: hidden pair<iterator,bool> result + the value).
// Name: the STLport 4.6 form of this body on its real element types (no PDB name set lists this instance).
// Callees: _M_insert 0x004316CF, _Rb_global<bool>::_M_decrement 0x004294E2, CBasicString<char>::Compare 0x00411570.
// Model: stlport/fable_map.h over fable_string.h (was a row-local STLport / CCharString model). The body of Compare must not be visible here: Fable.exe reads the
//   key of the value again after each call; with the body in sight the compiler keeps it in a register (202 bytes).
// Inline-budget: __forceinline CBasicString<char>::operator<, less<CCharString>::operator() and FABLE_RETAIL_CCHARSTRING_FORCEINLINE_LESS -- the size-built row keeps
//   them out of line, Fable.exe expands the key compare twice down to the call of Compare 0x00411570 (0x00431606, 201 bytes).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_LESS_INLINE
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_LESS
#include "fable_string.h"
// CBasicString<char>::operator< (Ego_r.pdb ??M?$CBasicString@D@@QBE_NABV0@@Z, home 0x00429950) is Compare(..) < 0; retail expands it here down to the call of Compare 0x00411570.
template<> FABLE_FORCEINLINE bool CBasicString<char>::operator<(const CBasicString<char>& other) const { return Compare(PData, other.PData) < 0; }
#pragma optimize("s", on)

#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_PASS22_LIP_SYNC_SAMPLE_READ   // the step back of insert_unique is _Rb_global<bool>::_M_decrement 0x004294E2 itself, so that no other copy of operator-- 0x0050DEE0 comes in
#include "stlport/fable_map.h"
namespace std { template<> FABLE_FORCEINLINE bool less<CCharString>::operator()(const CCharString& __x, const CCharString& __y) const { return __x < __y; } }   // the size file expands it
typedef std::pair<const CCharString, long> TValue;
typedef std::_Rb_tree<CCharString, TValue, std::_Select1st<TValue>, std::less<CCharString>, std::allocator<TValue> > TTree;
template std::pair<TTree::iterator, bool> TTree::insert_unique(const TValue&);
