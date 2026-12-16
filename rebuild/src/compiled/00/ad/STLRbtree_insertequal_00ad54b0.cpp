// std::_Rb_tree::insert_equal(const value_type& v) -- multimap insert for the optimiser's contraction multimap (multimap<float, CCountedPointer<CVertexPairContraction>>): descend on the float key, link below the last node visited
// Leaf: ?insert_equal@?$_Rb_tree@MU?$pair@$$CBMV?$CCountedPointer@VCVertexPairContraction@QuadricOptimiserInternals@@@@@std@@U?$_Select1st@U?$pair@$$CBMV?$CCountedPointer@VCVertexPairContraction@QuadricOptimiserInternals@@@@@std@@@2@U?$less@M@2@V?$allocator@U?$pair@$$CBMV?$CCountedPointer@VCVertexPairContraction@QuadricOptimiserInternals@@@@@std@@@2@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBMV?$CCountedPointer@VCVertexPairContraction@QuadricOptimiserInternals@@@@@std@@U?$_Nonconst_traits@U?$pair@$$CBMV?$CCountedPointer@VCVertexPairContraction@QuadricOptimiserInternals@@@@@std@@@2@@2@ABU?$pair@$$CBMV?$CCountedPointer@VCVertexPairContraction@QuadricOptimiserInternals@@@@@2@@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AD54B0, 0x40 bytes, thiscall, `ret 8` (hidden iterator result + the value
// reference), returns the result pointer.
// Identity: `fld [v] ; fcomp [x+10h] ; test ah,5 ; jp right` is `less<float>(v.first, key(x)) ? left : right` over
// a float key at node +0x10 -- the COptimisedPrimitive::VertexPairContractions multimap (Ego_r.pdb), whose
// erase(iterator) is 0x00AD4CA0. Catalog "BTree_FindAndInsert" is descriptive.
// Callee: _Rb_tree::_M_insert(x, y, v, w) @ 0x00AD4540 (thiscall, iterator returned through the hidden pointer,
// `ret 14h`; manifest "BTreeNode_InsertValue" is descriptive).
// Shape: STLport 4.x insert_equal: y = header, x = root; `while (x) { y = x; x = comp(v, key(x)) ? left : right; }`
// then `return _M_insert(x, y, v)` (w defaults to 0) forwarding the caller's hidden result pointer.
// Port (P4B_STL3, PLAN4 ruling C5-R1; R7: the shared header's emitted spelling is canonical): the row-local STLport model is replaced
//   by the unmodified stlport/fable_map.h (FABLE_RETAIL_STLP_MAP, FABLE_RETAIL_STLP_TREE_INSERT_EQUAL_BODY); the row keeps its element types and instantiates the
//   one member explicitly. LEAFEQ PASS against HEAD (same bytes and relocations under the respell map).
//   Was ?insert_equal@?$_Rb_tree@MV?$pair@$$CBMV?$CCountedPointer@VCVertexPairContraction@QuadricOptimiserInternals@@@@@std@@U?$_Select1st@V?$pair@$$CBMV?$CCountedPointer@VCVertexPairContraction@QuadricOptimiserInternals@@@@@std@@@2@V?$less@M@2@V?$allocator@V?$pair@$$CBMV?$CCountedPointer@VCVertexPairContraction@QuadricOptimiserInternals@@@@@std@@@2@@std@@QAE?AU?$_Rb_tree_iterator@V?$pair@$$CBMV?$CCountedPointer@VCVertexPairContraction@QuadricOptimiserInternals@@@@@std@@@2@ABV?$pair@$$CBMV?$CCountedPointer@VCVertexPairContraction@QuadricOptimiserInternals@@@@@2@@Z.
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_INSERT_EQUAL_BODY
#include "stlport/fable_map.h"
struct SCountInfo;
#include "engine/CCountedPointer.h"
namespace QuadricOptimiserInternals { class CVertexPairContraction; }
typedef std::pair<const float, CCountedPointer<QuadricOptimiserInternals::CVertexPairContraction> > V;
typedef std::_Rb_tree<float, V, std::_Select1st<V>, std::less<float>, std::allocator<V> > CPortTree;
template CPortTree::iterator CPortTree::insert_equal(const V&);
