// CNPCNameMapTree::_M_lower_bound(const unsigned __int64& k) const -- STLport _Rb_tree::_M_lower_bound of CThingManager::NPCNameMap (map<unsigned __int64, pair<CCharString, CWideString> >): the first node whose key is not below k, the header when none
// Leaf: ?_M_lower_bound@?$_Rb_tree@_KU?$pair@$$CB_KU?$pair@VCCharString@@VCWideString@@@std@@@std@@U?$_Select1st@U?$pair@$$CB_KU?$pair@VCCharString@@VCWideString@@@std@@@std@@@2@U?$less@_K@2@V?$allocator@U?$pair@$$CB_KU?$pair@VCCharString@@VCWideString@@@std@@@std@@@2@@std@@ABEPAU?$_Rb_tree_node@U?$pair@$$CB_KU?$pair@VCCharString@@VCWideString@@@std@@@std@@@2@AB_K@Z
//
// Retail 0x00528610, 55 bytes (+ int3 padding to 64), `ret 4`, node pointer in eax.  No callees (less<unsigned __int64> inline).
// Callers: map::lower_bound 0x00528FF0 (wraps the node in an iterator), CThingManager's NPCNameMap operator[]
//   0x0052B8B0 and 0x00529F50.
// Layout: Ego_r.pdb CThingManager::NPCNameMap +0xF4 = map<unsigned __int64, pair<CCharString, CWideString> >; STLport
//   tree = { _M_header (node pointer) +0, _M_node_count +4 }; node { _M_color +0, _M_parent +4, _M_left +8, _M_right +0xC,
//   value +0x10 } with the 64-bit key at +0x10/+0x14.
// Shape: `y = header; x = root; while (x) if (!(key(x) < k)) y = x, x = left(x); else x = right(x); return y;` -- k's two
//   halves load once into esi/edx; the unsigned 64-bit compare is high (`jb`/`ja`) then low (`jb`).
// Label: catalog "BinaryTree_LowerBound_Uint64" (propagated); this is the STLport lower-bound walk.
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_BOUNDS_BODY_PASS22
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#include "fable_string.h"
#include "stlport/fable_map.h"
typedef std::pair<const unsigned __int64, std::pair<CCharString, CWideString> > TNameValue;
typedef std::_Rb_tree<unsigned __int64, TNameValue, std::_Select1st<TNameValue>, std::less<unsigned __int64>, std::allocator<TNameValue> > TNameTree;
template std::_Rb_tree_node<TNameValue>* TNameTree::_M_lower_bound(const unsigned __int64&) const;
