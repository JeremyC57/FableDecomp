// std::_Rb_tree<CWideString, pair<const CWideString, bool>, _Select1st, less<CWideString> >::insert_unique(pair<iterator, bool>* result, const value_type& v) -- find v's insert position; insert it unless an equal key exists, return the iterator and whether it was inserted
// Retail: Fable.exe (TLC, VC7.1) @ 0x00485E5C, 146 bytes, `ret 8` (hidden pair<iterator, bool> result).
// Callers: CTCInGameMenu::VerifySignatureCached 0x0047ED0A (landed: "insert_unique 0x00485E5C", the Signatures cache of
// map<CWideString, bool>) and its CFrontEndManager twin 0x005957D9.
// Callees: CWideString::operator< @ 0x0099AF70, _Rb_global<bool>::_M_decrement @ 0x004294E2 (__cdecl), _M_insert @
// 0x00485BF0 (landed in this chunk; iterator by hidden pointer).
// Shape: STLport 4.x `insert_unique(const value_type&)`: walk down keeping `__comp` (starts `true`: `mov al,1`), `__j =
// iterator(__y)`; when `__comp` and `__j == begin()` insert with `_M_insert(/*__x*/ __y, __y, __v)` (the zero `__w`
// pushed from the exhausted `__x` register), else `--__j`; insert when key(j) < v, otherwise return (j, false).
// `_M_insert`'s iterator result is homed in the dead `v` argument slot. Size TU with a frame pointer.
// Label correction: catalog "RBTree_LowerBound_Iterator" is a guess.
// Leaf: ?insert_unique@?$_Rb_tree@VCWideString@@U?$pair@$$CBVCWideString@@_N@std@@U?$_Select1st@U?$pair@$$CBVCWideString@@_N@std@@@3@U?$less@VCWideString@@@3@V?$allocator@U?$pair@$$CBVCWideString@@_N@std@@@3@@std@@QAE?AU?$pair@U?$_Rb_tree_iterator@U?$pair@$$CBVCWideString@@_N@std@@U?$_Nonconst_traits@U?$pair@$$CBVCWideString@@_N@std@@@2@@std@@_N@2@ABU?$pair@$$CBVCWideString@@_N@2@@Z
#pragma optimize("s", on)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CWIDESTRING_RELATIONAL_PASS32   // CWideString::operator< 0x0099AF70
#define FABLE_RETAIL_STLP_MAP
#include "fable_string.h"
#include "stlport/fable_map.h"

typedef std::pair<const CWideString, bool> CSignature;
typedef std::_Rb_tree<CWideString, CSignature, std::_Select1st<CSignature>, std::less<CWideString>, std::allocator<CSignature> > CSignatureTree;
#pragma optimize("y", off)
template std::pair<CSignatureTree::iterator, bool> CSignatureTree::insert_unique(const CSignature&);
#pragma optimize("y", on)
