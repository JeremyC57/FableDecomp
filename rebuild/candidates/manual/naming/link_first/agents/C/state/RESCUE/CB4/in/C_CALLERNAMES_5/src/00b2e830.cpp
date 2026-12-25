// std::_Rb_tree::_M_lower_bound(const pair<long,long>& k) const -- STLport lower bound of the surface-composition manager's map<pair<long,long>, CEngineTextureMorph>: the first node whose key does not sort before k, the header when none
// Leaf: ?_M_lower_bound@?$_Rb_tree@U?$pair@JJ@std@@U?$pair@$$CBU?$pair@JJ@std@@VCEngineTextureMorph@@@2@U?$_Select1st@U?$pair@$$CBU?$pair@JJ@std@@VCEngineTextureMorph@@@std@@@2@U?$less@U?$pair@JJ@std@@@2@V?$allocator@U?$pair@$$CBU?$pair@JJ@std@@VCEngineTextureMorph@@@std@@@2@@std@@ABEPAU?$_Rb_tree_node@U?$pair@$$CBU?$pair@JJ@std@@VCEngineTextureMorph@@@std@@@2@ABU?$pair@JJ@2@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B2E830, length 53 bytes, `ret 4`, the node pointer in eax.
// Callers: map<pair<long,long>,CEngineTextureMorph>::operator[] @ 0x00B2F5E0 (call 0x00B2F5EE) and the map's other
//   lookups @ 0x00B2EA30 / 0x00B2EBB0 (their catalog names List_InitializeNode_44Bytes / CActiveFile::OnReadFinished are
//   propagated labels).
// Identity: Ego_r.pdb names map<pair<long,long>, CEngineTextureMorph> (find / lower_bound / _Lbound) and only one other
//   pair<long,long>-keyed tree (QuadricOptimiserInternals' CVertexPairContraction map); the 0x2C-byte node this tree's
//   _M_insert (0x00B2F060) allocates is 0x10 links + 8-byte key + the 0x14-byte retail CEngineTextureMorph
//   {OriginalTextureIndex, MorphID, vector<CCompositeBlendDesc> Blends}.
// Callees: none (pair's operator< is inline).
// Shape: STLport 4.6 `_M_lower_bound`: `y = header; x = root; while (x) if (!comp(key(x), k)) y = x, x = left(x); else
//   x = right(x); return y;` with the pair operator< (`x.first < y.first || (!(y.first < x.first) && x.second <
//   y.second)`) folded into the signed `jg`/`jl`/`jl` branch chain and k.first hoisted into esi.
// Label: the catalog's descriptive `RBTree_FindLE` -- this is the STLport lower bound.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_DECAL_HEAP                   // pair operator<
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_BOUNDS_BODY_PASS22
#include "stlport/fable_map.h"
#include "engine/CEngineTextureMorph.h"

typedef std::pair<const std::pair<long, long>, CEngineTextureMorph> CTextureMorphEntry;
template std::_Rb_tree_node<CTextureMorphEntry>* std::_Rb_tree<std::pair<long, long>, CTextureMorphEntry, std::_Select1st<CTextureMorphEntry>, std::less<std::pair<long, long> >, std::allocator<CTextureMorphEntry> >::_M_lower_bound(const std::pair<long, long>&) const;
