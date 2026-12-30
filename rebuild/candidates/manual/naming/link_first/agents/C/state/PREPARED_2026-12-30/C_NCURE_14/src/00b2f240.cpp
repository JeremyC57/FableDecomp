// std::_Rb_tree::insert_unique(iterator,const value_type&) -- Original STLport hinted unique insertion with signed lexicographic pair keys.
// Leaf: ?insert_unique@?$_Rb_tree@U?$pair@JJ@std@@U?$pair@$$CBU?$pair@JJ@std@@VCEngineTextureMorph@@@2@U?$_Select1st@U?$pair@$$CBU?$pair@JJ@std@@VCEngineTextureMorph@@@std@@@2@U?$less@U?$pair@JJ@std@@@2@V?$allocator@U?$pair@$$CBU?$pair@JJ@std@@VCEngineTextureMorph@@@std@@@2@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBU?$pair@JJ@std@@VCEngineTextureMorph@@@std@@U?$_Nonconst_traits@U?$pair@$$CBU?$pair@JJ@std@@VCEngineTextureMorph@@@std@@@2@@2@U32@ABU?$pair@$$CBU?$pair@JJ@std@@VCEngineTextureMorph@@@2@@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Identity: proven. Own map subscript00b2f657 constructs key pair and mapped two-long-plus-vector20 record via copy005bb346; original CEngineSurfaceCompositionManager GeneratedMorphs template and CEngineTextureMorph fields corroborate. Own insert00b2f060/unhinted00b2f130, iterator ++00b2e130/--00b2e5e0; comparator00ad11a0 shared with first tree.
// Layout: genuine tree/base/node/iterator hierarchy, allocator proxy header0, nodecount4, comparator8; node value16. Retail engine vector12 within texture morph.
#define FABLE_RETAIL_STLP_DECAL_HEAP
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_DECL_ONLY
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_STLP_MAP
#include "engine/CEngineTextureMorph.h"
#include "stlport/fable_map.h"

typedef std::pair<long, long> Key;
typedef std::pair<const Key, CEngineTextureMorph> Value;
typedef std::_Rb_tree<Key, Value, std::_Select1st<Value>, std::less<Key>, std::allocator<Value> > Tree;
template Tree::iterator Tree::insert_unique(Tree::iterator, const Value&);
