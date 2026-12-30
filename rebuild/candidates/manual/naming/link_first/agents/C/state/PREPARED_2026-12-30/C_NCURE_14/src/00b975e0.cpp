// std::_Rb_tree::insert_unique(iterator position, const value_type& v) -- (_Rb_tree<long, pair<long const, CCountedPointer<CEngineSceneMap> >, ...>) STLport 4.6 hinted unique insert: the begin / end / interior hint cases, falling back on the unhinted insert_unique when the hint does not bracket v
// Leaf: ?insert_unique@?$_Rb_tree@JU?$pair@$$CBJV?$CCountedPointer@VCEngineSceneMap@@@@@std@@U?$_Select1st@U?$pair@$$CBJV?$CCountedPointer@VCEngineSceneMap@@@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJV?$CCountedPointer@VCEngineSceneMap@@@@@std@@@2@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBJV?$CCountedPointer@VCEngineSceneMap@@@@@std@@U?$_Nonconst_traits@U?$pair@$$CBJV?$CCountedPointer@VCEngineSceneMap@@@@@std@@@2@@2@U32@ABU?$pair@$$CBJV?$CCountedPointer@VCEngineSceneMap@@@@@2@@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B975E0, 518 bytes (+ int3 padding), thiscall `ret 0Ch` (hidden iterator result,
//   position, v).
// Identity: _Rb_tree<long, pair<long const, CCountedPointer<CEngineSceneMap> >, ...> -- proven; evidence: its callers are the map's insert(iterator, const value_type&) 0x00B978F0 and operator[] 0x00B97C10 ({0, 0} default), which CEngineScene::GetMapAt 0x00B94BF0 applies to the inner map it gets from the outer operator[] 0x00B988E0 = Ego_r CEngineScene +4 map<long, map<long, CCountedPointer<CEngineSceneMap> > > (inner type); _M_insert 0x00B96F00 mallocs 0x1C-byte nodes.
// Label: the manifest's "std_set_insert_int_with_refcount" is propagated across byte-identical bodies (the seven rows differ only in their call
//   displacements); this is STLport 4.6 `_Rb_tree::insert_unique(iterator, const value_type&)` with a signed
//   (long / enum) key at node +0x10 (the signed compares are the only difference from this chunk's G028 rows).
// Callees (this instantiation): insert_unique(v) @ 0x00B96FE0 (pair result through a hidden pointer), _M_insert @ 0x00B96F00,
//   iterator operator++ @ 0x00B95B70 / operator-- @ 0x00B96070 (out of line, thiscall on the iterator).
// Model: the landed /O2 twin 0x00AD5030 (map<unsigned long, float>) verbatim, retyped: STLport 4.6 _Rb_tree /
//   _Rb_tree_iterator<_Value, _Nonconst_traits<_Value> >; operator++ / operator-- go through the static _Rb_global<bool>
//   steps (VC7.1 keeps the calls itself); _S_key reads `.first` directly (the _Select1st temporary makes
//   VC7.1 load the node key first).
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_DECL_ONLY
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_STLP_MAP
#include "engine/CCountedPointer.h"
#include "stlport/fable_map.h"
class CEngineSceneMap;

typedef std::pair<const long, CCountedPointer<CEngineSceneMap> > TValue;
typedef std::_Rb_tree<long, TValue, std::_Select1st<TValue>, std::less<long>, std::allocator<TValue> > TTree;
template TTree::iterator TTree::insert_unique(TTree::iterator, const TValue&);
