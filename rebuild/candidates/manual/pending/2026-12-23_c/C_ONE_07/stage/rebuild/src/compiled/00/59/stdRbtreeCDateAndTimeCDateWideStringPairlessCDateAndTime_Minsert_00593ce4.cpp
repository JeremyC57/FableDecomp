// std::_Rb_tree<CDateAndTime, CDateWideStringPair, less<CDateAndTime>>::_M_insert(x, y, const value_type& v, w) -- link a new (date, wide string) node under y, fix the header links, rebalance and count it
// Leaf: ?_M_insert@?$_Rb_tree@VCDateAndTime@@U?$pair@$$CBVCDateAndTime@@VCWideString@@@std@@U?$_Select1st@U?$pair@$$CBVCDateAndTime@@VCWideString@@@std@@@3@U?$less@VCDateAndTime@@@3@V?$allocator@U?$pair@$$CBVCDateAndTime@@VCWideString@@@std@@@3@@std@@AAE?AU?$_Rb_tree_iterator@U?$pair@$$CBVCDateAndTime@@VCWideString@@@std@@U?$_Nonconst_traits@U?$pair@$$CBVCDateAndTime@@VCWideString@@@std@@@2@@2@PAU_Rb_tree_node_base@2@0ABU?$pair@$$CBVCDateAndTime@@VCWideString@@@2@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00593CE4, 146 bytes, `ret 14h` (thiscall; the iterator result through the hidden
// pointer at [ebp+8], then x, y, v, w).
// Tree: map<CDateAndTime, CWideString> (Ego_r.pdb / FableWin.pdb `??A?$map@VCDateAndTime@@VCWideString@@...`), 0x30-byte
// nodes (key at +0x10, CWideString at +0x2C). Callees: _M_create_node(v) @ 0x005938B1 (malloc 0x30 + the pair copy
// ctor 0x005927F4), CDateAndTime::operator< const @ 0x009E9B80 (the inline less<CDateAndTime>), the STLport
// `_Rb_global<bool>::_Rebalance(node, root&)` @ 0x0042971D (`__cdecl`, landed).
// Only caller: insert_unique(const value_type&) @ 0x00593D76 (this chunk).
// Label: the catalog "CMemoryAllocatorVariableSize_InsertNode" is propagated: the body is STLport 4.x
// `_Rb_tree::_M_insert` verbatim (y == header, or w == 0 and (x != 0 or comp(KeyOfValue(v), key(y))) links left).
// Shape: this in edi, y in ebx, the new node in esi; the two `_M_create_node` calls stay separate (one per arm), the
// left arm's header update reloads the header and shares the right arm's `rightmost = z` store.
// The source keeps STLport's `parent, left, right` store order; VC7.1 schedules them as left, right, parent.
// Frame-pointer size TU: `optimize("y", off)` + `optimize("s", on)`.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CDATEANDTIME_LESS
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "engine/CDateAndTime.h"
typedef std::pair<const CDateAndTime, CWideString> TValue;
typedef std::_Rb_tree<CDateAndTime, TValue, std::_Select1st<TValue>, std::less<CDateAndTime>, std::allocator<TValue> > TTree;
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
#pragma optimize("y", off)
extern template std::_Rb_tree_node<TValue>* TTree::_M_create_node(const TValue&);   // 0x005938B1
template TTree::iterator TTree::_M_insert(std::_Rb_tree_node_base*, std::_Rb_tree_node_base*, const TValue&, std::_Rb_tree_node_base*);
