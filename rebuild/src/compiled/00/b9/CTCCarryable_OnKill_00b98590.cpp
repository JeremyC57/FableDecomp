// std::_Rb_tree of std::map<long, std::map<long, CCountedPointer<CEngineSceneMap> > >::clear() -- STLport 4.6 _tree.h clear(): erase the tree, reset the header, zero the count
// Leaf: ?clear@?$_Rb_tree@JU?$pair@$$CBJV?$map@JV?$CCountedPointer@VCEngineSceneMap@@@@U?$less@J@std@@V?$allocator@U?$pair@$$CBJV?$CCountedPointer@VCEngineSceneMap@@@@@std@@@3@@std@@@std@@U?$_Select1st@U?$pair@$$CBJV?$map@JV?$CCountedPointer@VCEngineSceneMap@@@@U?$less@J@std@@V?$allocator@U?$pair@$$CBJV?$CCountedPointer@VCEngineSceneMap@@@@@std@@@3@@std@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJV?$map@JV?$CCountedPointer@VCEngineSceneMap@@@@U?$less@J@std@@V?$allocator@U?$pair@$$CBJV?$CCountedPointer@VCEngineSceneMap@@@@@std@@@3@@std@@@std@@@2@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B98590; unreferenced in retail (no call, no data).
// Identity: it calls 0x00B98350, the _M_erase of the tree of std::map<long, std::map<long, CCountedPointer<CEngineSceneMap> > > (landed _M_insert 0x00B983D0 and insert_unique 0x00B985D0).
//   It is the only out-of-line clear of this tree, so it takes the tree's own clear, which the destructors and operator= use (descriptive_names.tsv
//   line, basis one-source:callee-tree).
// Was a shared stand-in name (CTCCarryable_OnKill).
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY                  // 0x00B98350
#include "engine/CCountedPointer.h"
#include "stlport/fable_map.h"
class CEngineSceneMap;

typedef std::pair<const long, std::map<long, CCountedPointer<CEngineSceneMap> > > Value;
template void std::_Rb_tree<long, Value, std::_Select1st<Value>, std::less<long>, std::allocator<Value> >::clear();
