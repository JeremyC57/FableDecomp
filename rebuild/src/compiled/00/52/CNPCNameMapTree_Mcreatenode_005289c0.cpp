// CNPCNameMapTree::_M_create_node(const value_type& x) -- STLport _Rb_tree::_M_create_node of CThingManager::NPCNameMap: malloc a 0x20-byte node and copy-construct the (UID, (name, display name)) pair into it
// Leaf: ?_M_create_node@?$_Rb_tree@_KU?$pair@$$CB_KU?$pair@VCCharString@@VCWideString@@@std@@@std@@U?$_Select1st@U?$pair@$$CB_KU?$pair@VCCharString@@VCWideString@@@std@@@std@@@2@U?$less@_K@2@V?$allocator@U?$pair@$$CB_KU?$pair@VCCharString@@VCWideString@@@std@@@std@@@2@@std@@IAEPAU?$_Rb_tree_node@U?$pair@$$CB_KU?$pair@VCCharString@@VCWideString@@@std@@@std@@@2@ABU?$pair@$$CB_KU?$pair@VCCharString@@VCWideString@@@std@@@2@@Z
//
// Retail 0x005289C0, 70 bytes, `ret 4`, node pointer in eax.  Callees: 0x00BFEA0E malloc (the node allocator),
//   0x0099EC30 CCharString::CCharString(const CCharString&), 0x0099B720 CWideString::CWideString(const CWideString&).
// Caller: the map's _M_insert 0x005293D0.
// Layout: Ego_r.pdb CThingManager::NPCNameMap +0xF4 = map<unsigned __int64, pair<CCharString, CWideString> >; node
//   { color +0, parent +4, left +8, right +0xC, value +0x10 } = 0x20 bytes: UID +0x10, CCharString +0x18, CWideString +0x1C.
// Shape: `tmp = allocate(1); _Construct(&tmp->_M_value_field, x); return tmp;` -- the TU has no /EHsc, so the
//   _STLP_TRY/_STLP_UNWIND deallocate is gone; the placement new keeps its null test (`test eax,eax / je`) on node+0x10.
//   `this` is never read (the allocator is stateless).
// Port (P4B_STL3, PLAN4 ruling C5-R1; R7: the shared header's emitted spelling is canonical): the row-local STLport model is replaced
//   by the unmodified stlport/fable_map.h (no opt-in); the row keeps its element types and instantiates the
//   one member explicitly. LEAFEQ PASS against HEAD (same bytes and relocations under the respell map).
//   Was ?_M_create_node@CNPCNameMapTree@@QAEPAU?$_Rb_tree_node@U?$pair@$$CB_KU?$pair@VCCharString@@VCWideString@@@std@@@std@@@@ABU?$pair@$$CB_KU?$pair@VCCharString@@VCWideString@@@std@@@std@@@Z.
#include "stlport/fable_map.h"
class CCharString {
public:
    const char* PString;
    CCharString(const CCharString& other);     // 0x0099EC30
};
class CWideString {
public:
    const unsigned short* PString;
    CWideString(const CWideString& other);     // 0x0099B720
};
typedef std::pair<const unsigned __int64, std::pair<CCharString, CWideString> > V;
typedef std::_Rb_tree<unsigned __int64, V, std::_Select1st<V>, std::less<unsigned __int64>, std::allocator<V> > CPortTree;
template CPortTree::_Link_type CPortTree::_M_create_node(const V&);
