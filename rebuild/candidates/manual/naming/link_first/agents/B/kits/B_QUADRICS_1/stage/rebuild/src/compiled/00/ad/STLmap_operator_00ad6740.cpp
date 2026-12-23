// std::map::operator[](const pair<long,long>& k) -- STLport subscript of the quadric optimiser's edge map (vertex pair -> counted contraction pointer): lower_bound, insert (k, null pointer) when absent, return the mapped pointer
// Leaf: ??A?$map@U?$pair@JJ@std@@V?$CCountedPointer@VCVertexPairContraction@QuadricOptimiserInternals@@@@U?$less@U?$pair@JJ@std@@@2@V?$allocator@U?$pair@$$CBU?$pair@JJ@std@@V?$CCountedPointer@VCVertexPairContraction@QuadricOptimiserInternals@@@@@std@@@2@@std@@QAEAAV?$CCountedPointer@VCVertexPairContraction@QuadricOptimiserInternals@@@@ABU?$pair@JJ@1@@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AD6740, 137 bytes (+ int3 padding), thiscall `ret 4`.
// Identity: map<pair<long,long>, CCountedPointer<QuadricOptimiserInternals::CVertexPairContraction> > (Ego_r.pdb; the
//   landed _M_lower_bound 0x00AD24F0 documents the family); single caller 0x00ACB913 indexes it with the (min, max)
//   unique-vertex pair of each primitive edge and fills an empty slot with a new contraction. The catalog label
//   "std::map_InsertOrFind" is descriptive.
// Callees: _Rb_tree::_M_lower_bound(k) @ 0x00AD24F0 (node pointer in eax), _Rb_tree::insert_unique(iterator, const
//   value_type&) @ 0x00AD5630 (the iterator result returned through the dead `k` argument slot, the hint iterator built
//   in its own argument slot by the iterator copy constructor), operator delete @ 0x00BFE9BC (the counted pointer's info
//   block when the temporary's release drops the last reference; the deleter is called through Info->DeleteFunc).
// Shape: STLport 4.6 map::operator[] verbatim: `i = lower_bound(k); if (i == end() || key_comp()(k, (*i).first)) i =
//   insert(i, value_type(k, __default_constructed((_Tp*)0))); return (*i).second;` -- the pair<long,long> operator<
//   is the signed lexicographic `jg`/`jl` test; the default CCountedPointer temporary folds away, the value_type
//   temporary's release re-reads Info after the call (insert_unique is out of line); &(*i).second is node + 0x18.
void __cdecl operator delete(void* p);                  // 0x00BFE9BC
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_DECAL_HEAP   // STLport pair operator<
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#include "stlport/fable_map.h"
#include "engine/CCountedPointer.h"
namespace QuadricOptimiserInternals { class CVertexPairContraction; }

template CCountedPointer<QuadricOptimiserInternals::CVertexPairContraction>&
std::map<std::pair<long, long>, CCountedPointer<QuadricOptimiserInternals::CVertexPairContraction> >::operator[](const std::pair<long, long>&);
