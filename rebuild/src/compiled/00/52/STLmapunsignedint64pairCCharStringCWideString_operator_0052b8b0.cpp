// std::map<unsigned __int64, pair<CCharString, CWideString> >::operator[](const unsigned __int64& k) -- STLport map subscript of CThingManager::NPCNameMap: find the first node not below k; unless its key equals k insert (k, empty name pair) there; return a reference to the mapped (name, display name) pair
// Leaf: ??A?$map@_KU?$pair@VCCharString@@VCWideString@@@std@@U?$less@_K@2@V?$allocator@U?$pair@$$CB_KU?$pair@VCCharString@@VCWideString@@@std@@@std@@@2@@std@@QAEAAU?$pair@VCCharString@@VCWideString@@@1@AB_K@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0052B8B0, 178 bytes, `ret 4` (thiscall: &k).
// Callees: _M_lower_bound(const key&) const 0x00528610 (out of line; manifest "BinaryTree_LowerBound_Uint64"),
//   insert_unique(iterator hint, const value_type&) 0x0052A2D0 (the iterator result through the hidden pointer, homed
//   in the dead `k` argument slot), CCharString() 0x0099E4B0, CWideString() 0x0099AED0, CCharString copy ctor
//   0x0099EC30, CWideString copy ctor 0x0099B720, ~CWideString 0x0099B510, ~CCharString 0x0099EAE0.
// Callers: CThingManager 0x00521AB3 / 0x00521ACB (SetNameForThing), 0x005256BA, 0x00525BF6.
// Label correction: catalogued as "CParticleMorphs_Load"; it is STLport `map::operator[]` of
//   map<unsigned __int64, pair<CCharString, CWideString> > (Ego_r.pdb CThingManager::NPCNameMap).
// Layout: STLport map = its `_Rb_tree` { _M_header (node pointer) +0, _M_node_count +4, empty comparator +8 }; nodes
//   { colour, parent, left, right, value +0x10: the UID, CCharString +0x18, CWideString +0x1c } -- the mapped pair is
//   node +0x18.
// Shape: STLport 4.x `iterator __i = lower_bound(__k); if (__i == end() || key_comp()(__k, (*__i).first)) __i =
//   insert(__i, value_type(__k, _Tp())); return (*__i).second;` -- `_Tp()` is built first (two default constructors),
//   then the value_type temporary (key words, then the inner pair's memberwise copy); the hint iterator is passed
//   by value through its user copy constructor (built in the argument area); the temporaries die in reverse order.
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#include "fable_string.h"
#include "stlport/fable_map.h"
template std::pair<CCharString, CWideString>& std::map<unsigned __int64, std::pair<CCharString, CWideString> >::operator[](const unsigned __int64&);
