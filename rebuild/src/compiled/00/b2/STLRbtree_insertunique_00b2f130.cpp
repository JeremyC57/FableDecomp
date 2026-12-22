// std map<std::pair<long, long>, CEngineTextureMorph> tree -- STLport 4.6 _tree.c insert_unique(const value_type&)
// Leaf: ?insert_unique@?$_Rb_tree@U?$pair@JJ@std@@U?$pair@$$CBU?$pair@JJ@std@@VCEngineTextureMorph@@@2@U?$_Select1st@U?$pair@$$CBU?$pair@JJ@std@@VCEngineTextureMorph@@@std@@@2@U?$less@U?$pair@JJ@std@@@2@V?$allocator@U?$pair@$$CBU?$pair@JJ@std@@VCEngineTextureMorph@@@std@@@2@@std@@QAE?AU?$pair@U?$_Rb_tree_iterator@U?$pair@$$CBU?$pair@JJ@std@@VCEngineTextureMorph@@@std@@U?$_Nonconst_traits@U?$pair@$$CBU?$pair@JJ@std@@VCEngineTextureMorph@@@std@@@2@@std@@_N@2@ABU?$pair@$$CBU?$pair@JJ@std@@VCEngineTextureMorph@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B2F130.
// Identity: calls the iterator operator-- 0x00B2E5E0; type as in the row of that iterator
// Model: the shared stlport/fable_map.h and the element type's shared header; the explicit instantiation emits the member as its own COMDAT.
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_STLP_DECAL_HEAP   // pair operator<
#define FABLE_RETAIL_STLP_MAP
#include "engine/CEngineTextureMorph.h"
#include "stlport/fable_map.h"
template std::pair<std::_Rb_tree_iterator<std::pair<std::pair<long, long> const, CEngineTextureMorph >, std::_Nonconst_traits<std::pair<std::pair<long, long> const, CEngineTextureMorph > > >, bool> std::_Rb_tree<std::pair<long, long>, std::pair<std::pair<long, long> const, CEngineTextureMorph >, std::_Select1st<std::pair<std::pair<long, long> const, CEngineTextureMorph > >, std::less<std::pair<long, long> >, std::allocator<std::pair<std::pair<long, long> const, CEngineTextureMorph > > >::insert_unique(const std::pair<std::pair<long, long> const, CEngineTextureMorph >&);
