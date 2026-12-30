// std::_Rb_tree::insert_unique(iterator,const value_type&) -- Original STLport hinted unique insertion with signed lexicographic pair keys.
// Leaf: ?insert_unique@?$_Rb_tree@U?$pair@JJ@std@@U?$pair@$$CBU?$pair@JJ@std@@V?$CCountedPointer@VCVertexPairContraction@QuadricOptimiserInternals@@@@@2@U?$_Select1st@U?$pair@$$CBU?$pair@JJ@std@@V?$CCountedPointer@VCVertexPairContraction@QuadricOptimiserInternals@@@@@std@@@2@U?$less@U?$pair@JJ@std@@@2@V?$allocator@U?$pair@$$CBU?$pair@JJ@std@@V?$CCountedPointer@VCVertexPairContraction@QuadricOptimiserInternals@@@@@std@@@2@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBU?$pair@JJ@std@@V?$CCountedPointer@VCVertexPairContraction@QuadricOptimiserInternals@@@@@std@@U?$_Nonconst_traits@U?$pair@$$CBU?$pair@JJ@std@@V?$CCountedPointer@VCVertexPairContraction@QuadricOptimiserInternals@@@@@std@@@2@@2@U32@ABU?$pair@$$CBU?$pair@JJ@std@@V?$CCountedPointer@VCVertexPairContraction@QuadricOptimiserInternals@@@@@2@@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Identity: proven. Own callers00ad6094/00ad6799 and insert00ad4620/unhinted00ad4720 establish pair<long,long> key and CCountedPointer<QuadricOptimiserInternals::CVertexPairContraction> value; original optimizer PDB template corroborates.
// Layout: genuine tree/base/node/iterator hierarchy, allocator proxy header0, nodecount4, comparator8; node value16. Retail engine vector12 within texture morph.
#include "rebuild_abi.h"
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_STLP_DECAL_HEAP   // the comparison of two pairs
#include "stlport/fable_map.h"
#include "engine/CCountedPointer.h"
namespace QuadricOptimiserInternals { class CVertexPairContraction; }

typedef std::pair<long, long> Key;
typedef std::pair<const Key, CCountedPointer<QuadricOptimiserInternals::CVertexPairContraction> > Value;
typedef std::_Rb_tree<Key, Value, std::_Select1st<Value>, std::less<Key>, std::allocator<Value> > Tree;
template Tree::iterator Tree::insert_unique(Tree::iterator, const Value&);
