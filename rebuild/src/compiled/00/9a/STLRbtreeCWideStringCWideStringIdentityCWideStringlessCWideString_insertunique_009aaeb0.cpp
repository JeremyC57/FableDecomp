// std::_Rb_tree<CWideString, CWideString, _Identity<CWideString>, less<CWideString> >::insert_unique(const CWideString& v) -- set<CWideString> insert: find v's position, insert it unless an equal string exists, return the iterator and whether it was inserted
// Leaf: ?insert_unique@?$_Rb_tree@VCWideString@@V1@U?$_Identity@VCWideString@@@std@@U?$less@VCWideString@@@3@V?$allocator@VCWideString@@@3@@std@@QAE?AU?$pair@U?$_Rb_tree_iterator@VCWideString@@U?$_Nonconst_traits@VCWideString@@@std@@@std@@_N@2@ABVCWideString@@@Z
// Port (P4B_STL4, PLAN4 rulings R7 / C5-R1: the shared header's emitted spelling is canonical; R7 port class, the callee takes
//   what the ported caller relocates to): the row-local STLport model is replaced by the unmodified stlport/fable_map.h
//   (FABLE_RETAIL_STLP_MAP, FABLE_RETAIL_STLP_SET, FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY); the row keeps its element types. LEAFEQ PASS against HEAD (same bytes and
//   relocations under the respell map).
//   Was ?insert_unique@?$_Rb_tree@VCWideString@@V1@U?$_Identity@VCWideString@@@std@@U?$less@VCWideString@@@3@@std@@QAE?AU?$pair@U?$_Rb_tree_iterator@VCWideString@@@std@@_N@2@ABVCWideString@@@Z.
// Retail: Fable.exe (TLC, VC7.1) @ 0x009AAEB0, 155 bytes, thiscall `ret 8` (hidden pair<iterator, bool> result). Catalog
// name "RBTree_LowerBound" is a guess. Callers: CBankFileManager 0x009A7A63 / 0x009A7DBC (CreatedRetailBanks, the
// set<CWideString> at +0x28) and 0x009AB68D.
// Callees: CWideString::operator< @ 0x0099AF70, iterator::operator--() @ 0x009AA3E0 (thiscall, out of line; its
// body is in this TU), _M_insert @
// 0x009AA900 (this chunk; iterator by hidden pointer).
// Shape: STLport 4.6 `insert_unique(const value_type&)` verbatim (the landed 0x00485E5C is the same source in a size TU):
// `__comp` starts true (`mov al,1`), `__j` and `_M_insert`'s iterator result are both homed in the v argument slot.
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#include <new>
#include "stlport/fable_map.h"
class CWideString {
public:
    void* PStringData;                                      // +0x00
    bool operator<(const CWideString& other) const;         // 0x0099AF70
};

namespace std {
template pair<_Rb_tree<CWideString, CWideString, _Identity<CWideString>, less<CWideString>, allocator<CWideString> >::iterator, bool> _Rb_tree<CWideString, CWideString, _Identity<CWideString>, less<CWideString>, allocator<CWideString> >::insert_unique(const CWideString&);
}
