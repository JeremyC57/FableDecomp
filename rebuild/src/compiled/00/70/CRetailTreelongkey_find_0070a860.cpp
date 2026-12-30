// std::_Rb_tree<long, pair<const long, CEngineTextureDecal>, ..>::find<long>(const long& k) -- STLport 4.6 _tree.h: the node with key k, or end()
// Leaf: ??$find@J@?$_Rb_tree@JU?$pair@$$CBJVCEngineTextureDecal@@@std@@U?$_Select1st@U?$pair@$$CBJVCEngineTextureDecal@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJVCEngineTextureDecal@@@std@@@2@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBJVCEngineTextureDecal@@@std@@U?$_Nonconst_traits@U?$pair@$$CBJVCEngineTextureDecal@@@std@@@2@@1@ABJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0070A860, 71 bytes, `ret 8` (hidden iterator result, k).
// Caller: CTCTextureDecal::PeekEngineDecals 0x0070A570, map<long, CEngineTextureDecal>::find on its local map. In no PDB; STLport's member template
//   on the proven element types.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_FIND_MEMBER_TEMPLATE
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#include "stlport/fable_map.h"
#include "engine/CEngineTextureDecal.h"

typedef std::_Rb_tree<long, std::pair<const long, CEngineTextureDecal>, std::_Select1st<std::pair<const long, CEngineTextureDecal> >, std::less<long>, std::allocator<std::pair<const long, CEngineTextureDecal> > > CEngineTextureDecalTree;
template CEngineTextureDecalTree::iterator CEngineTextureDecalTree::find<long>(const long&);
