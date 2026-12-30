// std::_Rb_tree<pair<long, long>, pair<const pair<long, long>, CEngineTextureMorph>, ..>::_M_lower_bound(const pair<long, long>& k) const -- STLport 4.6 _tree.h: the first node whose key is not less than k
// Leaf: ?_M_lower_bound@?$_Rb_tree@U?$pair@JJ@std@@U?$pair@$$CBU?$pair@JJ@std@@VCEngineTextureMorph@@@2@U?$_Select1st@U?$pair@$$CBU?$pair@JJ@std@@VCEngineTextureMorph@@@std@@@2@U?$less@U?$pair@JJ@std@@@2@V?$allocator@U?$pair@$$CBU?$pair@JJ@std@@VCEngineTextureMorph@@@std@@@2@@std@@ABEPAU?$_Rb_tree_node@U?$pair@$$CBU?$pair@JJ@std@@VCEngineTextureMorph@@@std@@@2@ABU?$pair@JJ@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B2E830, 53 bytes, thiscall, `ret 4`, the node pointer in eax.
// Callers: map<pair<long, long>, CEngineTextureMorph>::operator[] 0x00B2F5E0 and the map's lookups 0x00B2EA30 / 0x00B2EBB0.
// Identity: Ego_r.pdb CEngineSurfaceCompositionManager::GeneratedMorphs is that map; the pair's operator< is expanded (signed `jg`/`jl`/`jl`).
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_DECAL_HEAP   // pair operator<
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_BOUNDS_BODY_PASS22
#include "stlport/fable_map.h"
#include "engine/CEngineTextureMorph.h"

typedef std::pair<const std::pair<long, long>, CEngineTextureMorph> CTextureMorphEntry;
typedef std::_Rb_tree<std::pair<long, long>, CTextureMorphEntry, std::_Select1st<CTextureMorphEntry>, std::less<std::pair<long, long> >, std::allocator<CTextureMorphEntry> > CTextureMorphTree;
template std::_Rb_tree_node<CTextureMorphEntry>* CTextureMorphTree::_M_lower_bound(const std::pair<long, long>&) const;
