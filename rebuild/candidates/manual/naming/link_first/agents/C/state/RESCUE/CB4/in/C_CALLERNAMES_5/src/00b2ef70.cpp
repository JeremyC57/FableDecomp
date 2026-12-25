// std::_Rb_tree<..>::_M_create_node(const value_type& x) of map<pair<long, long>, CEngineTextureMorph> -- allocate a 44-byte node and copy-construct the value at +0x10
// Leaf: ?_M_create_node@?$_Rb_tree@U?$pair@JJ@std@@U?$pair@$$CBU?$pair@JJ@std@@VCEngineTextureMorph@@@2@U?$_Select1st@U?$pair@$$CBU?$pair@JJ@std@@VCEngineTextureMorph@@@std@@@2@U?$less@U?$pair@JJ@std@@@2@V?$allocator@U?$pair@$$CBU?$pair@JJ@std@@VCEngineTextureMorph@@@std@@@2@@std@@IAEPAU?$_Rb_tree_node@U?$pair@$$CBU?$pair@JJ@std@@VCEngineTextureMorph@@@std@@@2@ABU?$pair@$$CBU?$pair@JJ@std@@VCEngineTextureMorph@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B2EF70, 64 bytes. Name: bound by the landed _M_insert of the same tree (STLport 4.6 _tree.h).
// Callees: malloc 0x00BFEA0E, vector<CCompositeBlendDesc>'s copy constructor 0x005BB346.
// Pick-any: ??0CEngineTextureMorph@@QAE@ABV0@@Z (home 0x005BB9FA) is emitted here but not referenced; the copy is the one the landed 0x00B2F060 emits (PK_DEBT).
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY        // 0x005BB346
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_DECAL_HEAP                   // pair operator<
#include "stlport/fable_map.h"
#include "engine/CEngineTextureMorph.h"

typedef std::pair<const std::pair<long, long>, CEngineTextureMorph> CTextureMorphEntry;
template std::_Rb_tree_node<CTextureMorphEntry>* std::_Rb_tree<std::pair<long, long>, CTextureMorphEntry, std::_Select1st<CTextureMorphEntry>, std::less<std::pair<long, long> >, std::allocator<CTextureMorphEntry> >::_M_create_node(const CTextureMorphEntry&);
